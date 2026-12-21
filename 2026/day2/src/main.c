#include "count.h"

#define INPUT "input/input.txt"

int main() {
    printf("distance traveled: %d\n", get_distance(INPUT));
    printf(" maximal distance: %d\n", get_rearranged_distance(INPUT));
    return 0;
}