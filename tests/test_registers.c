#include <assert.h>

int parse_register(const char *name);

int main(void) {
    /* Valid registers */
    assert(parse_register("x0") == 0);
    assert(parse_register("x5") == 5);
    assert(parse_register("x31") == 31);

    /* Invalid registers */
    assert(parse_register(0) == -1);
    assert(parse_register("") == -1);
    assert(parse_register("x") == -1);
    assert(parse_register("x-1") == -1);
    assert(parse_register("x01") == -1);
    assert(parse_register("x32") == -1);
    assert(parse_register("y1") == -1);
    assert(parse_register("X1") == -1);
    assert(parse_register("x1a") == -1);

    return 0;
}
