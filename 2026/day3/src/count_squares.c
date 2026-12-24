#include "count_squares.h"

typedef struct {
    unsigned int rows;
    unsigned int cols;
} Shape;
typedef char MapCell;
typedef char* MapRow;
typedef MapRow* Map;

Shape _read_file_to_map(Map * out_map_p, char * filepath);
void _free_map(Map map);
unsigned int _count_squares(Map map, Shape shape);

unsigned int count_squares(char * filepath) {
    unsigned int count = 0;
    Shape shape;
    Map map = NULL;

    shape = _read_file_to_map(&map, filepath);
    if (!map || shape.rows == 0 || shape.cols == 0) {
        goto cleanup;
    }

    count = _count_squares(map, shape);

    cleanup:
    _free_map(map);

    return count;
}

int _read_map_row(Shape * shape_p, Map out_map, FILE * fp, size_t i);

Shape _read_file_to_map(Map * out_map_p, char * filepath) {
    FILE * fp = NULL;
    Shape shape = {0,0};
    int ret = 0;
    
    if (!out_map_p) {
        perror("need a nonnull pointer to make a map in _read_file_to_map\n");
    }
    if (*out_map_p != NULL) {
        perror("out_map_p parameter does not point to NULL. nullify before passing to _read_file_to_map\n");
        return shape;
    }
    fp = fopen(filepath, "r");
    if (!fp) {
        perror("file open failed\n");
        return shape;
    }
    *out_map_p = malloc(sizeof(MapRow) * MAX_MAP_H);
    if (!*out_map_p) {
        perror("map height allocation failed\n");
        goto cleanup;
    }
    for (size_t i=0; i<MAX_MAP_H; i++) {
        (*out_map_p)[i] = NULL;
    }

    for (size_t i=0; i<MAX_MAP_H; i++) {

        ret = _read_map_row(
            &shape, *out_map_p, fp, i
        );

        // 0 for worked and needs to continue
        if (ret == 0) {
            continue;
        }
        // 1 for eof reached
        if (ret == 1) {
            break;
        }
        // 2 for something went wrong
        if (ret == 2) {
            _free_map(*out_map_p);
            
            shape.rows = 0; shape.cols = 0;
            goto cleanup;
        }

    }

    cleanup:
    fclose(fp);
    return shape;
}

int _read_map_row(Shape * shape_p, Map out_map, FILE * fp, size_t i) {
    
    static char buf[MAX_MAP_W] = {0};
    fgets(buf, MAX_MAP_W, fp);
    if (feof(fp)) {return 1;}
    
    shape_p->rows++;
    
    out_map[i] = malloc(sizeof(MapCell) * MAX_MAP_W);
    if (!out_map[i]) {return 2;}
    
    size_t eol_index = 0;
    for (size_t j=0; j<MAX_MAP_W; j++) {
        out_map[i][j] = buf[j];
        if (buf[j] == '\n') {
            eol_index = j;
            break;
        }
    }

    // used to find correct shape
    if (eol_index > shape_p->cols) {
        shape_p->cols = eol_index;
    }

    // if never set or line never read
    if (eol_index == 0) {
        perror("eol never found in a line. Make sure max_map_w is correct\n");
        return 2;
    }

    return 0;
}

void _free_map(Map map) {
    for (size_t i=0; i<MAX_MAP_H; i++) {
        free(map[i]);
    }
    free(map);
}

size_t _count_from_cell(Map map, Shape shape, size_t row, size_t col);

unsigned int _count_squares(Map map, Shape shape) {
    if (!map || shape.rows == 0 || shape.cols == 0) {
        perror("faulty data given to _count_squares\n");
        return 0;
    }

    MapRow curr_row = NULL;
    unsigned int count = 0;

    // we don't need to check the final row as there as no cells below it
    for (size_t i=0; i<shape.rows - 1; i++) {
        curr_row = map[i];

        for (size_t j=0; j<shape.cols - 1; j++) {
            if (curr_row[j] == FILL_C) {
                count += _count_from_cell(map, shape, i, j);
            }
        }
    }

    return count;
}

// assumes inputs are good from parent
size_t _count_from_cell(Map map, Shape shape, size_t row, size_t col) {
    int is_square = 0;
    unsigned int count = 0;

    size_t search_max_cols = shape.cols - col;
    size_t search_max_rows = shape.rows - row;

    // max has to never go over the edges of the square
    size_t search_max;
    if (search_max_cols < search_max_rows) {
        search_max = search_max_cols;
    } else {
        search_max = search_max_rows;
    }

    // checks if the other corners of a potential square are filled
    for (size_t r=1; r<search_max; r++) {
        is_square = (map[row][col+r] == FILL_C)
        && (map[row+r][col] == FILL_C)
        && (map[row+r][col+r] == FILL_C);

        if (is_square) {count++;}
    }

    return count;
}

unsigned int _count_rotated_squares(Map map, Shape shape);

unsigned int count_rotated_squares(char * filepath) {
    unsigned int count = 0;
    Shape shape;
    Map map = NULL;

    shape = _read_file_to_map(&map, filepath);
    if (!map || shape.rows == 0 || shape.cols == 0) {
        goto cleanup;
    }

    count = _count_rotated_squares(map, shape);

    cleanup:
    _free_map(map);

    return count;
}

size_t _count_rotated_from_cell(Map map, Shape shape, size_t row, size_t col);

unsigned int _count_rotated_squares(Map map, Shape shape) {
    if (!map || shape.rows == 0 || shape.cols == 0) {
        perror("faulty data given to _count_squares\n");
        return 0;
    }

    MapRow curr_row = NULL;
    unsigned int count = 0;

    // we don't need to check the final row as there as no cells below it
    for (size_t i=0; i<shape.rows - 1; i++) {
        curr_row = map[i];

        for (size_t j=0; j<shape.cols - 1; j++) {
            if (curr_row[j] == FILL_C) {
                count += _count_rotated_from_cell(map, shape, i, j);
            }
        }
    }

    return count;
}

unsigned int _check_rotated_square(Map map, Shape shape, size_t row, size_t col, int row_tf, int col_tf);

size_t _count_rotated_from_cell(Map map, Shape shape, size_t row, size_t col) {

    unsigned int count = 0;

    // dp = displacement
    size_t max_row_dp = shape.rows - row;
    size_t max_col_dp = shape.cols - col;

    size_t curr_row;
    size_t curr_col;
    MapCell curr_cell;
    for (size_t i=0; i<max_row_dp; i++) {
        for (size_t j=1; j<max_col_dp; j++) {
            curr_row = row + i;
            curr_col = col + j;

            curr_cell = map[curr_row][curr_col];
            if (curr_cell == FILL_C) {
                count += _check_rotated_square(
                    map, shape, curr_row, curr_col, (int) i, (int) j
                );
            }
        }
    }

    return count;
}

int _in_bounds(long long row, long long col, Shape shape);

unsigned int _check_rotated_square(Map map, Shape shape, size_t row, size_t col, int row_tf, int col_tf) {
    long long curr_row = row;
    long long curr_col = col;
    // tf = transform
    long last_row_tf = row_tf;
    long last_col_tf = col_tf;
    long next_row_tf;
    long next_col_tf;

    unsigned int is_square = 1;

    // 2 instead of 3 because there are two confirmed corners already
    for (int i=0; i<2; i++) {
        next_row_tf = last_col_tf;
        next_col_tf = last_row_tf * -1;

        curr_row += next_row_tf;
        curr_col += next_col_tf;

        if (!_in_bounds(curr_row, curr_col, shape)) {return 0;}

        is_square &= map[curr_row][curr_col] == FILL_C;

        last_row_tf = next_row_tf;
        last_col_tf = next_col_tf;
    }

    return is_square;
}

int _in_bounds(long long row, long long col, Shape shape) {
    if (
        row < 0
        || row >= shape.rows
        || col < 0
        || col >= shape.cols
    ) {return 0;}

    return 1;
}