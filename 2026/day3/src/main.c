#include "count_squares.h"

int main() {
    size_t count = 0;

    count = count_rotated_squares("input/input.txt");
    printf("count=%lu\n", count);

    return 0;
}