#define  _POSIX_C_SOURCE 200809L

#include <config.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

#ifdef ENABLE_NLS
#include <libintl.h>
#define _(STRING) gettext(STRING)
#else
#define _(STRING) (STRING)
#endif

#ifndef LOCALEDIR
#define LOCALEDIR "./locale"
#endif


int guess_number() {
    int l = 1;
    int r = 100;
    char *answer = NULL;
    size_t size = 0;

    printf(_("Think of a number between 1 and 100.\n"));

    while (l < r) {
        int m = (l + r) / 2;
        printf(_("Is your number greater than %d?\n"), m);
        printf(" (%s/%s)\n", _("Yes"), _("No"));

        if (getline(&answer, &size, stdin) == -1) {
            fprintf(stderr, "%s\n", _("Error reading answer"));
            free(answer);
            return 1;
        }

        answer[strcspn(answer, "\n")] = '\0';

        if (strcmp(answer, _("Yes")) == 0) {
            l = m + 1;
        } else if (strcmp(answer, _("No")) == 0) {
            r = m;
        } else {
            fprintf(stderr, "%s\n", _("Invalid answer"));
        }
    }

    printf(_("This is your number: %d!\n"), l);
    free(answer);
    return 0;
}

int main() {
    setlocale(LC_ALL, "");
#ifdef ENABLE_NLS
    bindtextdomain("guess", LOCALEDIR);
    textdomain("guess");
#endif

    return guess_number();
}
