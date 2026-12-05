#include <stdlib.h>
#include <stdio.h>

int main (int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <source_file> <destination_file>\n", argv[0]);
        return 1;
    }
    FILE *source_file = fopen(argv[1], "rb");
    if (!source_file) {
        fprintf(stderr, "Error opening source file\n");
        return 2;
    }
    FILE *destination_file = fopen(argv[2], "wb");
    if (!destination_file) {
        fprintf(stderr, "Error opening destination file\n");
        fclose(source_file);
        return 3;
    }
    fseek(source_file, 0, SEEK_END);
    long size = ftell(source_file);
    fseek(source_file, 0, SEEK_SET);
    if (size < 0) {
        fprintf(stderr, "Error determining file size\n");
        fclose(source_file);
        fclose(destination_file);
        return 4;
    }
    char *buffer = malloc(size);
    if (!buffer) {
        fprintf(stderr, "Error allocating memory\n");
        fclose(source_file);
        fclose(destination_file);
        return 5;
    }
    size_t n = fread(buffer, 1, size, source_file);
    if (n != size) {
        fprintf(stderr, "Error reading source file\n");
        fclose(source_file);
        fclose(destination_file);
        remove(argv[2]); // Remove the destination file if it was created
        free(buffer);
        return 6;
    }
    n = fwrite(buffer, 1, size, destination_file);
    if (n != size) {
        fprintf(stderr, "Error writing to destination file\n");
        fclose(source_file);
        fclose(destination_file);
        remove(argv[2]); // Remove the destination file if it was created
        free(buffer);
        return 7;
    }
    if (fclose(destination_file) != 0) {
        fprintf(stderr, "Error closing destination file\n");
        return 8;
    }

    if (fclose(source_file) != 0) {
        fprintf(stderr, "Error closing source file\n");
        return 9;
    }

    if (remove(argv[1]) != 0) {
        fprintf(stderr, "Error removing source file\n");
        return 10;
    }
    free(buffer);
    return 0;
}