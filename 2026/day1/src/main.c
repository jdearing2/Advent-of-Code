#include "read.h"

int main() {
    char * filepath = "input/input.txt";

    printf(
        "highest out: %d\n",
        read_input_highest(filepath)
    );

    printf(
        "lowest out: %d\n",
        read_input_lowest(filepath)
    );

    return 0;
}