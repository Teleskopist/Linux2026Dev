#include <stdio.h>
#include <string.h>
#include <dlfcn.h>
#include <errno.h>

typedef int (*remove_type)(const char *);

int remove(const char *filename) {
    const char *name = strrchr(filename, '/');
    name = name ? name + 1 : filename;

    if (strstr(name, "PROTECT")) {
        errno = EPERM;
        return -1;
    }

    remove_type original_remove = (remove_type)dlsym(RTLD_NEXT, "remove");

    return original_remove(filename);
}
