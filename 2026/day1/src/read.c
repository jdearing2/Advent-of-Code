#include "read.h"

void _update_highest(int * arr, int * highest, int num_highest, int new);

int read_input_highest(char * filepath) {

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
                _update_highest(arr, highest, NUM_HIGHEST, new);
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

void _find_lowest(int out[], int arr[], int num_lowest, int max_found);

int read_input_lowest(char * filepath) {

    int * arr = calloc(ARR_SIZE, sizeof(int));

    FILE * fp = fopen(filepath, "r");
    if (!fp) {
        perror("fopen");
        return 0;
    }

    unsigned char buffer[BUFFER_SIZE];
    size_t ret;

    int max_found = 0;
    int new = 0;
    char prep_str[2] = {'a', '\0'};
    while (!feof(fp)) {
        ret = fread(buffer, sizeof(*buffer), BUFFER_SIZE, fp);

        for (size_t i=0; i<ret; i++) {
            if (buffer[i] == '\n') {
                if (new > max_found) {
                    max_found = new;
                }
                arr[new] += 1;
                new = 0;
            }
            else {
                new *= 10;
                prep_str[0] = buffer[i];
                new += atoi(prep_str);
            }
        }
    }

    int lowest[NUM_HIGHEST];
    _find_lowest(lowest, arr, NUM_LOWEST, max_found);
    
    fclose(fp);
    unsigned int out = 1;
    for (int i=0; i<NUM_HIGHEST; i++) {
        out *= lowest[i];
        printf("highest - %d: %d\n", i, lowest[i]);
    }
    free(arr);
    arr = NULL;

    return out;
}

void _update_highest(int * arr, int * highest, int num_highest, int new) {
    int temp;
    int already_counted = 0;
    for (int i = 0; i<num_highest; i++) {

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

void _update_lowest(int out[], int arr[], int num_lowest, int i);

void _find_lowest(int out[], int arr[], int num_lowest, int max_found) {
    for (int i=0; i<num_lowest; i++) {
        out[i] = -1;
    }

    for (int i=0; i<max_found; i++) {
        _update_lowest(out, arr, num_lowest, i);
    }
}

void _update_lowest(int out[], int arr[], int num_lowest, int new) {
    int i = 0; // index; set here to allow moving where the start is algorithmically
    int is_lower;
    int temp;

    if (arr[new] == 0) {return;}

    // loop finds existing entry so it doesn't recount it, if exists
    for (int j=0; j<num_lowest; j++) {
        if (new == out[j]) {
            i = j+1;
            break;
        }
    }

    // doesn't find existing entry in counted lowest and needs to be inserted
    if (i == 0) {
        is_lower = (arr[new] < arr[out[i]]) || out[i] == -1;

        if (is_lower) {
            out[i] = new;
        }
        i++;
    }

    do {
        is_lower = arr[out[i-1]] < arr[out[i]] || out[i] == -1;
        if (!is_lower) {
            break; // if lower than current element, will be lower than following elements
        }

        // switches if ordered backwards
        temp = out[i-1];
        out[i-1] = out[i];
        out[i] = temp;

        i++;
    } while (i < num_lowest);
}
