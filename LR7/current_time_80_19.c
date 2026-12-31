#include <stdio.h>
#include <time.h>

int main(void) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    if (!t) {
        return 1;
    }

    char buf[64];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", t);

    FILE *f = fopen("/home/vlada/current_time.log", "a");
    if (!f) {
        perror("fopen");
        return 1;
    }

    fprintf(f, "[%s] current_time_80_19 executed\n", buf);
    fclose(f);
    return 0;
}
