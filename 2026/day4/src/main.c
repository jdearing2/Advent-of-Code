#include "print_bc.h"

int main() {
    unsigned int ans = count_instructions(4000, "input/input.txt");
    printf("      ans = %u\n", ans);
    unsigned int giant_ans = count_big_instruction(4000, "input/input.txt");
    printf("giant ans = %u\n", giant_ans);
}