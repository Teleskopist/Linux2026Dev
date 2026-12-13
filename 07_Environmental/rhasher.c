#include <config.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <ctype.h>
#include <rhash.h>
#include <errno.h>
#include <unistd.h>

#ifdef HAVE_READLINE
#include <readline/readline.h>
#include <readline/history.h>
#endif

unsigned get_algo(const char *name) {
    if (strcasecmp(name, "MD5") == 0)
        return RHASH_MD5;

    if (strcasecmp(name, "SHA1") == 0)
        return RHASH_SHA1;

    if (strcasecmp(name, "TTH") == 0)
        return RHASH_TTH;

    return 0;
}

void calculate_hash(unsigned algo, const char *input, int format) {
    unsigned char digest[64];
    char output[130];
    int res;

    if (input[0] == '"') {
        const char *msg = input + 1;
        size_t len = strlen(msg);

        if (len > 0 && msg[len - 1] == '"')
            len--;

        res = rhash_msg(algo, msg, len, digest);

        if (res < 0) {
            fprintf(stderr, "Message digest calculation error\n");
            return;
        }
    } else {
        res = rhash_file(algo, input, digest);

        if (res < 0) {
            fprintf(stderr, "Error hashing file \"%s\": %s\n",
                    input, strerror(errno));
            return;
        }
    }

    size_t n = rhash_print_bytes(
        output,
        digest,
        rhash_get_digest_size(algo),
        format
    );

    output[n] = '\0';

    printf("%s\n", output);
}

void process_command(char *line) {
    char *algorithm = strtok(line, " \t\r\n");
    char *input = strtok(NULL, " \t\r\n");

    if (!algorithm || !input) {
        fprintf(stderr, "Invalid command\n");
        return;
    }

    unsigned algo = get_algo(algorithm);

    if (algo == 0) {
        fprintf(stderr, "Unknown algorithm: %s\n", algorithm);
        return;
    }

    int format = isupper((unsigned char)algorithm[0])
        ? RHPR_HEX
        : RHPR_BASE64;

    calculate_hash(algo, input, format);
}

int main() {
    rhash_library_init();

    char *line = NULL;

#ifdef HAVE_READLINE
    if (isatty(STDIN_FILENO)) {
        while ((line = readline("")) != NULL) {
            if (*line)
                add_history(line);

            process_command(line);
            free(line);
        }

        clear_history();
        return 0;
    }
#endif

    size_t size = 0;

    while (getline(&line, &size, stdin) != -1) {
        process_command(line);
    }

    free(line);

    return 0;
}
