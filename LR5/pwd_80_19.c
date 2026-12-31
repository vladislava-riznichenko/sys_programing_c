#define _DEFAULT_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <getopt.h>
#include <limits.h>

static void print_help(const char *prog) {
    printf("Використання: %s [-L | -P] [ОПЦІЇ]\n", prog);
    printf("Виводить ім'я поточної робочої директорії.\n\n");
    printf("  -L         Вивести логічний шлях (з $PWD, враховуючи символічні лінки)\n");
    printf("  -P         Вивести фізичний шлях (розкриваючи всі символічні лінки)\n");
    printf("  --help     Показати цю довідку та завершити роботу\n");
    printf("  --version  Показати версію утиліти\n");
    printf("  --author   Показати ім'я та прізвище розробника\n");
}

int main(int argc, char *argv[]) {
    int physical = 0;
    static struct option long_opts[] = {
        {"help", no_argument, NULL, 'h'},
        {"version", no_argument, NULL, 'v'},
        {"author", no_argument, NULL, 'a'},
        {NULL, 0, NULL, 0}
    };

    int opt;
    while ((opt = getopt_long(argc, argv, "LP", long_opts, NULL)) != -1) {
        switch (opt) {
            case 'L':
                physical = 0;
                break;
            case 'P':
                physical = 1;
                break;
            case 'h':
                print_help(argv[0]);
                return 0;
            case 'v':
                printf("pwd_80_19 версія 1.0.0\n");
                return 0;
            case 'a':
                printf("Розробник: Владислава Різниченко\n");
                return 0;
            default:
                print_help(argv[0]);
                return 1;
        }
    }

    if (physical) {
        char *real = realpath(".", NULL);
        if (!real) {
            perror("realpath");
            return 1;
        }
        printf("%s\n", real);
        free(real);
    } else {
        const char *env_pwd = getenv("PWD");
        if (env_pwd && env_pwd[0] == '/') {
            printf("%s\n", env_pwd);
        } else {
            char buf[PATH_MAX];
            if (getcwd(buf, sizeof(buf))) {
                printf("%s\n", buf);
            } else {
                perror("getcwd");
                return 1;
            }
        }
    }

    return 0;
}
