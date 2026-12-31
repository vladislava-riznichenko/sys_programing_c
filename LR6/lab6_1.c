#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <errno.h>

static void make_dir(const char *path) {
    if (mkdir(path, 0755) == -1 && errno != EEXIST) {
        perror(path);
    }
}

static void make_file(const char *path, const char *content) {
    FILE *f = fopen(path, "w");
    if (!f) {
        perror(path);
        return;
    }
    if (content) {
        fputs(content, f);
    }
    fclose(f);
}

static void create_structure(const char *root) {
    char p[512];
    make_dir(root);

    snprintf(p, sizeof(p), "%s/.git", root);
    make_dir(p);
    snprintf(p, sizeof(p), "%s/.git/config", root);
    make_file(p, "[core]\n");

    snprintf(p, sizeof(p), "%s/src", root);
    make_dir(p);
    snprintf(p, sizeof(p), "%s/src/main.c", root);
    make_file(p, "int main() { return 0; }\n");

    snprintf(p, sizeof(p), "%s/bin", root);
    make_dir(p);

    snprintf(p, sizeof(p), "%s/docs", root);
    make_dir(p);
    snprintf(p, sizeof(p), "%s/docs/manual.txt", root);
    make_file(p, "Manual\n");
    snprintf(p, sizeof(p), "%s/docs/presentation.pdf", root);
    make_file(p, "PDF\n");

    snprintf(p, sizeof(p), "%s/docs/img", root);
    make_dir(p);
    snprintf(p, sizeof(p), "%s/docs/img/cat.jpg", root);
    make_file(p, "JPG\n");
    snprintf(p, sizeof(p), "%s/docs/img/dog.png", root);
    make_file(p, "PNG\n");

    snprintf(p, sizeof(p), "%s/README.md", root);
    make_file(p, "# Lab 6\n");
}

static int cmp_names(const void *a, const void *b) {
    const char *sa = *(const char *const *)a;
    const char *sb = *(const char *const *)b;
    return strcmp(sa, sb);
}

static void print_tree(const char *path, const char *prefix, int *dirs, int *files) {
    DIR *dp = opendir(path);
    if (!dp) {
        perror(path);
        return;
    }

    char *names[256];
    int count = 0;
    struct dirent *entry;
    while ((entry = readdir(dp)) != NULL && count < 256) {
        if (entry->d_name[0] == '.') {
            continue;
        }
        names[count] = strdup(entry->d_name);
        if (names[count]) {
            count++;
        }
    }
    closedir(dp);

    qsort(names, count, sizeof(char *), cmp_names);

    for (int i = 0; i < count; i++) {
        int is_last = (i == count - 1);
        char full[512];
        snprintf(full, sizeof(full), "%s/%s", path, names[i]);

        struct stat st;
        if (stat(full, &st) == -1) {
            perror(full);
            free(names[i]);
            continue;
        }

        printf("%s%s%s\n", prefix, is_last ? "└── " : "├── ", names[i]);

        if (S_ISDIR(st.st_mode)) {
            (*dirs)++;
            char next_prefix[512];
            snprintf(next_prefix, sizeof(next_prefix), "%s%s", prefix, is_last ? "    " : "│   ");
            print_tree(full, next_prefix, dirs, files);
        } else {
            (*files)++;
        }
        free(names[i]);
    }
}

int main(void) {
    const char *root = "lab6_19";
    create_structure(root);

    int dirs = 0;
    int files = 0;
    printf("%s\n", root);
    print_tree(root, "", &dirs, &files);
    printf("\n%d directories, %d files\n", dirs, files);
    return 0;
}
