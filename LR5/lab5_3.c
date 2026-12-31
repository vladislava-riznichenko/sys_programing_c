#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>

static char logLevel[32] = "info";
static int logInterval = 5;
static volatile sig_atomic_t reload_flag = 0;

void loadConfig(void) {
    FILE *f = fopen("config.txt", "r");
    if (!f) {
        perror("fopen config.txt");
        return;
    }
    char level[32];
    int interval;
    if (fscanf(f, "%31s %d", level, &interval) == 2 && interval > 0) {
        strncpy(logLevel, level, sizeof(logLevel) - 1);
        logLevel[sizeof(logLevel) - 1] = '\0';
        logInterval = interval;
    }
    fclose(f);
    printf("[CONFIG LOADED] logLevel: \"%s\", logInterval: %d\n\n", logLevel, logInterval);
    fflush(stdout);
}

void handle_sigusr1(int sig) {
    (void)sig;
    reload_flag = 1;
}

int main() {
    struct sigaction sa;
    sa.sa_handler = handle_sigusr1;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;

    if (sigaction(SIGUSR1, &sa, NULL) == -1) {
        perror("sigaction");
        return 1;
    }

    loadConfig();

    pid_t pid = getpid();
    printf("PID процесу: %d\n", pid);
    printf("Команда для перезавантаження конфігурації:\n");
    printf("  kill -USR1 %d\n\n", pid);
    fflush(stdout);

    while (1) {
        if (reload_flag) {
            reload_flag = 0;
            loadConfig();
        }
        printf("[%s] Повідомлення системи (інтервал %d сек)...\n", logLevel, logInterval);
        fflush(stdout);
        sleep((unsigned int)logInterval);
    }

    return 0;
}
