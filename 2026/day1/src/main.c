#include "read.h"

int main() {
    char * filepath = "input/input.txt";

    printf(
        "out: %d\n",
        read_input(filepath)
    );

    return 0;
}