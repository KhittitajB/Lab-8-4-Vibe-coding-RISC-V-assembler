#include <ctype.h>

int parse_register(const char *name) {
    int value;

    if (name == 0) {
        return -1;
    }

    if (name[0] != 'x') {
        return -1;
    }

    if (!isdigit((unsigned char)name[1])) {
        return -1;
    }

    if (name[1] == '0' && name[2] != '\0') {
        return -1;
    }

    value = 0;
    for (int i = 1; name[i] != '\0'; i++) {
        if (!isdigit((unsigned char)name[i])) {
            return -1;
        }
        value = (value * 10) + (name[i] - '0');
    }

    if (value < 0 || value > 31) {
        return -1;
    }

    return value;
}
