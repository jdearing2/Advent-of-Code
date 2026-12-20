#include "read.h"

void _update_highest(int * arr, int * highest, int new);

int read_input(char * filepath) {

    int * arr = calloc(ARR_SIZE, sizeof(int));

    FILE * fp = fopen(filepath, "r");
    if (!fp) {
        perror("fopen");
        return 0;
    }

    unsigned char buffer[BUFFER_SIZE];
    size_t ret;
    int highest[NUM_HIGHEST];

    int new = 0;
    char prep_str[2] = {'a', '\0'};
    while (!feof(fp)) {
        ret = fread(buffer, sizeof(*buffer), BUFFER_SIZE, fp);

        for (size_t i=0; i<ret; i++) {
            if (buffer[i] == '\n') {
                // printf("new = %d\n", new);
                arr[new] += 1;
                _update_highest(arr, highest, new);
                new = 0;
            }
            else {
                new *= 10;
                prep_str[0] = buffer[i];
                new += atoi(prep_str);
            }
        }
    }

    
    fclose(fp);
    unsigned int out = 1;
    for (int i=0; i<NUM_HIGHEST; i++) {
        out *= highest[i];
        printf("highest - %d: %d\n", i, highest[i]);
    }
    free(arr);
    arr = NULL;

    return out;
}

void _update_highest(int * arr, int * highest, int new) {
    int temp;
    int already_counted = 0;
    for (int i = 0; i<NUM_HIGHEST; i++) {

        already_counted = 0;
        for (int j=i-1; j>=0; j--) {
            already_counted |= (highest[j] == highest[i]);
        }

        if (arr[new] > arr[highest[i]] || already_counted) {
            temp = highest[i];
            highest[i] = new;
            new = temp;
        }
    }
}
