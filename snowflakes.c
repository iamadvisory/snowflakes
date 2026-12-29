/*
 * snowflakes.c
 *
 * BSD 3-Clause LICENSE
 *
 * Copyright (c) 2026 iamadvisory
 */

#include <stdint.h>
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

void draw_snowflakes(long long int input_chars, long long int chance, long long int input_time) {
    disable_canon_and_echo(STDIN_FILENO, &saved_term);
    enter_alt_screen();

    long long int chars = input_chars + 2;

    char line[chars];

    srand((unsigned long long int)time(NULL));

    for (;;) {
        for (long long int i = 0; i < input_chars; i++) {
            line[i] = ((rand() % 100) < chance) ? '*' : ' ';
        }
        line[input_chars] = '\n';
        line[input_chars + 1] = '\0';

        long long int rc = poll(&pfd, 1, input_time);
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
}

int main(void)
{
    long long int chars = 0;
    long long int chance = 0;
    long long int time = 0;

    printf("Enter the amount of chars: ");
    if (scanf("%lld", &chars) != 1) {
        return 1;
    }
    printf("\n");

    printf("Enter the chance: ");
    if (scanf("%lld", &chance) != 1) {
        return 1;
    }
    printf("\n");

    printf("Enter the time (1000 is recomended): ");
    if (scanf("%lld", &time) != 1) {
        return 1;
    }
    printf("\n");

    if (chars > 0 && chance > 0 && time > 0) {
        draw_snowflakes(chars, chance, time);
    } else {
        return 1;
    }

    return 0;
}
