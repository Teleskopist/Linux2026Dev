#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

long parse_number(char *arg) {
    char *endptr;

    long val = strtol(arg, &endptr, 10);
    if (*endptr != '\0' || endptr == arg) {
        fprintf(stderr, "Invalid number: %s\n", arg);
        exit(1);
    }

    return val;
}

void help() {
    printf("Usage:\n ./range N\n ./range M N\n ./range M N S\n");
}

void print_sequence(long start, long stop, long step) {
    for (long i = start; step > 0 ? i < stop : i > stop; i += step) {
        printf("%ld\n", i);
        if (step > 0 && i > LONG_MAX - step)
            break;

        if (step < 0 && i < LONG_MIN - step)
            break;
    }
}

int main(int argc, char *argv[]) {
    long start = 0;
    long stop = 0;
    long step = 1;
    switch (argc) {
        case 2:
            stop = parse_number(argv[1]);
            break;
        case 3:
            start = parse_number(argv[1]);
            stop = parse_number(argv[2]);
            break;
        case 4:
            start = parse_number(argv[1]);
            stop = parse_number(argv[2]);
            step = parse_number(argv[3]);
            break;
        default:
            help();
            return argc == 1 ? 0 : 1;
    }

    if (step == 0) {
        printf("Step cannot be zero. Using default step=1\n");
        step = 1;
    }
    print_sequence(start, stop, step);
    return 0;
}
