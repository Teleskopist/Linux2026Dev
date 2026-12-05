#include <stdio.h>
#include <string.h>

#define BUFFER_SIZE 4096

int copy_file(FILE *src, FILE *dst) {
    char buffer[BUFFER_SIZE];
    size_t n;

    while ((n = fread(buffer, 1, sizeof(buffer), src)) > 0) {
        if (fwrite(buffer, 1, n, dst) != n || ferror(dst)) {
            fprintf(stderr, "Error writing to destination file\n");
            return 5;
        }
    }

    if (ferror(src)) {
        fprintf(stderr, "Error reading source file\n");
        return 6;
    }

    if (fflush(dst) != 0) {
        fprintf(stderr, "Error flushing destination file\n");
        return 7;
    }

    return 0;
}

int close_files(FILE *source_file, FILE *destination_file, int result) {
    if (destination_file && fclose(destination_file) != 0) {
        fprintf(stderr, "Error closing destination file\n");
        if (result == 0)
            result = 8;
    }

    if (source_file && fclose(source_file) != 0) {
        fprintf(stderr, "Error closing source file\n");
        if (result == 0)
            result = 9;
    }

    return result;
}

int main (int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <source_file> <destination_file>\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], argv[2]) == 0) {
        fprintf(stderr, "Source and destination are the same file\n");
        return 2;
    }

    FILE *source_file = fopen(argv[1], "rb");
    if (!source_file) {
        fprintf(stderr, "Error opening source file\n");
        return 3;
    }
    FILE *destination_file = fopen(argv[2], "wb");
    if (!destination_file) {
        fprintf(stderr, "Error opening destination file\n");
        return close_files(source_file, NULL, 4);
    }

    int result = copy_file(source_file, destination_file);
    result = close_files(source_file, destination_file, result);

    if (result == 0) {
        if (remove(argv[1]) != 0) {
            fprintf(stderr, "Error removing source file\n");
            result = 10;
        }
    }

    if (result != 0) {
        if (remove(argv[2]) != 0) {
            fprintf(stderr, "Error removing destination file\n");
            return 11;
        }
    }

    return result;
}
