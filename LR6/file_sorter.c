#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <dirent.h>
#include <getopt.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <errno.h>
#include <stdarg.h>

static FILE *log_fp = NULL;

static void log_msg(const char *fmt, ...) {
    va_list args1, args2;
    va_start(args1, fmt);
    va_copy(args2, args1);
    vprintf(fmt, args1);
    if (log_fp) {
        vfprintf(log_fp, fmt, args2);
        fflush(log_fp);
    }
    va_end(args2);
    va_end(args1);
}

static const char *get_category(const char *filename) {
    const char *dot = strrchr(filename, '.');
    if (!dot || dot == filename) {
        return "Other";
    }
    if (strcasecmp(dot, ".txt") == 0 || strcasecmp(dot, ".md") == 0) {
        return "Documents";
    }
    if (strcasecmp(dot, ".c") == 0 || strcasecmp(dot, ".h") == 0 || strcasecmp(dot, ".go") == 0) {
        return "Sources";
    }
    if (strcasecmp(dot, ".jpg") == 0 || strcasecmp(dot, ".png") == 0) {
        return "Images";
    }
    if (strcasecmp(dot, ".pdf") == 0) {
        return "PDFs";
    }
    return "Other";
}

static int ensure_dir(const char *path) {
    struct stat st;
    if (stat(path, &st) == 0 && S_ISDIR(st.st_mode)) {
        return 0;
    }
    if (mkdir(path, 0755) == -1) {
        log_msg("Помилка створення директорії %s: %s\n", path, strerror(errno));
        return -1;
    }
    log_msg("Створено директорію: %s\n", path);
    return 0;
}

static void scan_and_sort(const char *src_dir, const char *dest_root) {
    DIR *dp = opendir(src_dir);
    if (!dp) {
        log_msg("Помилка відкриття директорії %s: %s\n", src_dir, strerror(errno));
        return;
    }

    struct dirent *entry;
    while ((entry = readdir(dp)) != NULL) {
        if (entry->d_name[0] == '.') {
            continue;
        }

        char src_path[512];
        snprintf(src_path, sizeof(src_path), "%s/%s", src_dir, entry->d_name);

        struct stat st;
        if (stat(src_path, &st) == -1) {
            log_msg("Помилка stat для %s: %s\n", src_path, strerror(errno));
            continue;
        }

        if (S_ISDIR(st.st_mode)) {
            scan_and_sort(src_path, dest_root);
        } else if (S_ISREG(st.st_mode)) {
            const char *cat = get_category(entry->d_name);
            char cat_dir[512];
            snprintf(cat_dir, sizeof(cat_dir), "%s/%s", dest_root, cat);
            if (ensure_dir(cat_dir) != 0) {
                continue;
            }
            char dst_path[512];
            snprintf(dst_path, sizeof(dst_path), "%s/%s", cat_dir, entry->d_name);
            if (rename(src_path, dst_path) == -1) {
                log_msg("Помилка переміщення %s -> %s: %s\n", src_path, dst_path, strerror(errno));
            } else {
                log_msg("Переміщено: %s -> %s\n", src_path, dst_path);
            }
        }
    }

    closedir(dp);
}

int main(int argc, char *argv[]) {
    const char *source = NULL;
    const char *dest = NULL;

    static struct option long_opts[] = {
        {"source", required_argument, NULL, 's'},
        {"dest", required_argument, NULL, 'd'},
        {NULL, 0, NULL, 0}
    };

    int opt;
    while ((opt = getopt_long(argc, argv, "s:d:", long_opts, NULL)) != -1) {
        if (opt == 's') {
            source = optarg;
        } else if (opt == 'd') {
            dest = optarg;
        }
    }

    if (!source || !dest) {
        fprintf(stderr, "Використання: %s --source=<папка> --dest=<папка>\n", argv[0]);
        return 1;
    }

    log_fp = fopen("sort_report.log", "w");
    if (!log_fp) {
        perror("sort_report.log");
        return 1;
    }

    log_msg("--- Програма сортування запущена ---\n");
    if (ensure_dir(dest) == 0) {
        scan_and_sort(source, dest);
    }
    log_msg("Сортування завершено! Див. 'sort_report.log'.\n");

    fclose(log_fp);
    return 0;
}
