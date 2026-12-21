#include "count.h"

size_t _read_file_to_str(char * out, char * filepath);
int _color_to_int(char color);
void _all_colors_to_ints(int * out, char * colors, size_t size);

unsigned int get_distance(char * filepath) {
    char * colors = NULL;
    int * positions = NULL;
    unsigned int distance = 0;
    size_t ret = 0;

    colors = malloc(sizeof(char) * ALLOWED_SIZE);
    if (!colors) {goto cleanup;}

    ret = _read_file_to_str(colors, filepath);

    positions = malloc(sizeof(int) * ret);
    if (!positions) {goto cleanup;}

    _all_colors_to_ints(positions, colors, ret);

    int curr = 0;
    int next = positions[0];

    size_t i = 0;
    while (next != -1) {
        if (next <= curr) {next += 6;}
        distance += next - curr;

        curr = positions[i];
        next = positions[i+1];
        i++;
    }
    
    cleanup:
    free(colors);
    free(positions);
    return distance;
}

unsigned int get_rearranged_distance(char * filepath) {
    char * colors = NULL;
    int * positions = NULL;
    unsigned int distance = 0;
    size_t ret = 0;

    colors = malloc(sizeof(char) * ALLOWED_SIZE);
    if (!colors) {goto cleanup;}

    ret = _read_file_to_str(colors, filepath);

    positions = malloc(sizeof(int) * ret);
    if (!positions) {goto cleanup;}

    _all_colors_to_ints(positions, colors, ret);

    int colors_count[6] = {0};

    int curr = positions[0];
    size_t n_pos = 0; // num of position commands to use
    while (curr != -1) {
        colors_count[curr]++;
        n_pos++;
        curr = positions[n_pos];
    }
    /* the while loop hypothetically overcounts since it counts the -1, but
    since it starts at index 0 then goes over by one it just changes from a max
    index to a real count */

    // add distance from red commands
    distance += 6 * colors_count[0];
    n_pos -= colors_count[0];

    for (int curr_col=5; curr_col > 0; curr_col--) {
        if (n_pos == 0) {break;}
        distance += (6 * colors_count[curr_col]) - 1;
        n_pos -= colors_count[curr_col];
    }

    cleanup:
    free(colors);
    free(positions);
    return distance;
}

/* free your memory later or suffer eternal consequences */
size_t _read_file_to_str(char * out, char * filepath) {
    FILE * fp = fopen(filepath, "r");
    if (!fp) {return -1;}

    size_t ret;

    if (ALLOWED_SIZE > BUFSIZ) {
        perror("no functionality for allowed size greater than buffer size\n");
        exit(-1);
    }
    ret = fread(out, sizeof(char), ALLOWED_SIZE, fp);

    fclose(fp);
    return ret;
}

int _color_to_int(char color) {
    switch (color) {
        case 'r': return 0;
        case 'o': return 1;
        case 'y': return 2;
        case 'g': return 3;
        case 'b': return 4;
        case 'v': return 5;
        default: return -1; // terminus when measuring distance
    }
}

void _all_colors_to_ints(int * out, char * colors, size_t size) {
    for (size_t i = 0; i < size; i++) {
        out[i] = _color_to_int(colors[i]);
    }
}
