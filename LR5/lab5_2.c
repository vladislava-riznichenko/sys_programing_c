#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <execinfo.h>

void handle_sigquit(int sig) {
    (void)sig;
    const char msg[] = "\n--- Stack Trace (SIGQUIT) ---\n";
    (void)write(STDOUT_FILENO, msg, sizeof(msg) - 1);

    void *frames[32];
    int n = backtrace(frames, 32);
    backtrace_symbols_fd(frames, n, STDOUT_FILENO);
    _exit(0);
}

int main() {
    struct sigaction sa;
    sa.sa_handler = handle_sigquit;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;

    if (sigaction(SIGQUIT, &sa, NULL) == -1) {
        perror("sigaction");
        return 1;
    }

    pid_t pid = getpid();
    printf("Програму запущено. PID процесу: %d\n", pid);
    printf("Команда для надсилання сигналу з іншого терміналу:\n");
    printf("  kill -3 %d\n\n", pid);
    printf("Очікування сигналу... (Натисніть Ctrl+\\ у цьому терміналі для перевірки)\n");
    fflush(stdout);

    while (1) {
        pause();
    }

    return 0;
}
