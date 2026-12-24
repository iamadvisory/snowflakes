/*
 * snowflakes.c
 *
 * MIT License
 *
 * Copyright (c) 2026 iamadvisory
 */

#include <stdio.h>
#include <stdlib.h>
#include <sys/poll.h>
#include <time.h>
#include <poll.h>
#include <unistd.h>
#include <termios.h>

struct pollfd pfd = {
    .fd = STDIN_FILENO,
    .events = POLLIN,
    .revents = 0
};

struct termios saved_term;

int disable_canon_and_echo(int fd, struct termios *saved)
{
    struct termios raw;

    if (tcgetattr(fd, saved) == -1) {
        return -1;
    }

    raw = *saved;
    raw.c_lflag &= (tcflag_t)~(ICANON | ECHO);
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 0;

    return tcsetattr(fd, TCSAFLUSH, &raw);
}

int enable_canon_and_echo(int fd, const struct termios *saved)
{
    return tcsetattr(fd, TCSAFLUSH, saved);
}

void enter_alt_screen(void) {
    fputs("\x1b[?1049h\x1b[?25l\x1b[2J\x1b[H", stdout);
    fflush(stdout);
}

void leave_alt_screen(void) {
    fputs("\x1b[?25h\x1b[?1049l", stdout);
    fflush(stdout);
}

int main(void)
{
    disable_canon_and_echo(STDIN_FILENO, &saved_term);
    enter_alt_screen();

    char line[18];

    srand((unsigned int)time(NULL));

    int chance = 20; 

    for (;;) {
        for (int i = 0; i < 16; i++) {
            line[i] = ((rand() % 100) < chance) ? '*' : ' ';
        }
        line[16] = '\n';
        line[17] = '\0';

        int rc = poll(&pfd, 1, 1000);
        if (rc > 0 && (pfd.revents & POLLIN)) {
            char ch;
            if (read(STDIN_FILENO, &ch, 1) == 1 && ch == 'q') {
                break;
            }
        }

        printf("%s", line);
    }

    enable_canon_and_echo(STDIN_FILENO, &saved_term);
    leave_alt_screen();
    return 0;
}
