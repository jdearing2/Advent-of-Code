#include "print_bc.h"

size_t _read_codes(char *** out_p, size_t n, char * filepath);
void _free_codes(char ** out, size_t n);
unsigned int _find_instruction_len(char * code, size_t max_code_len);

unsigned int count_instructions(size_t n, char * filepath) {
    char ** codes = NULL;
    size_t num_codes = _read_codes(&codes, n, filepath);
    unsigned int count = 0;

    unsigned int line_count = 0;
    for (size_t i=0; i<num_codes; i++) {
        line_count = _find_instruction_len(codes[i], MAX_CODE_LEN);
        // printf("line %lu - len %u\n", i+1, line_count);
        count += line_count;
    }

    _free_codes(codes, n);
    return count;
}

// void test() {
//     char ** codes = NULL;
//     size_t num_codes = _read_codes(&codes, 3, "input/input.txt");

//     for (size_t i=0; i<num_codes; i++) {
//        printf("%s\n", codes[i]);
//     }

//     _free_codes(codes, 3);
// }

size_t _read_codes(char *** out_p, size_t n, char * filepath) {
    if (!out_p || !filepath) {return 0;}

    *out_p = malloc(sizeof(char *) * n);
    char ** out = *out_p;
    if (!out) {return 0;}
    for (size_t i=0; i<n; i++) {
        out[i] = NULL;
    }

    FILE * fp = fopen(filepath, "r");
    if (!fp) {free(*out_p); out_p = NULL; return 0;}

    char line[BUFSIZ];
    size_t count;

    for (size_t i=0; i<n; i++) {
        fgets(line, MAX_CODE_LEN, fp);
        
        if (feof(fp)) {
            count = i;
            break;
        }

        (*out_p)[i] = malloc(sizeof(char) * MAX_CODE_LEN);
        if (!out[i]) {_free_codes(out, n); fclose(fp); return 0;}
        
        strncpy((*out_p)[i], line, MAX_CODE_LEN-1);

    }

    fclose(fp);
    return count;
}

void _free_codes(char ** codes, size_t n) {
    for (size_t i=0; i<n; i++) {
        if (!codes[i]) {break;}
        free(codes[i]);
    }
    free(codes);
}

bool _check_candidate_i(char * cand, char * code, unsigned int len, size_t i);
unsigned int _next_candidate(char * cand, char * code, unsigned int len, size_t i);

unsigned int _find_instruction_len(char * code, size_t max_code_len) {
    unsigned int len = 0;
    
    if (max_code_len < 1) {return 0;}
    char cand[max_code_len];

    size_t i = 0;
    bool cand_works;

    while (code[i] != '\n') {
        if (i >= max_code_len) {
            perror("while loop never found terminus in _find_instruction_len\n");
            exit(1);
        }
        
        // printf("\niter %lu\n", i);
        cand_works = _check_candidate_i(cand, code, len, i);

        if (!cand_works) {
            len = _next_candidate(cand, code, len, i);
        }
        
        i++;
    }

    return len;
}

bool _check_candidate_i(char * cand, char * code, unsigned int len, size_t i) {
    if (len == 0) {
        return false;
    }
    
    char curr_cand = cand[i % len];
    char curr_code = code[i];

    // printf("%lu: %c -> %c\n", i, curr_cand, curr_code);

    if (curr_code == WILDCARD) {
        return true;
    }
    if (curr_cand == curr_code) {
        return true;
    }
    if (curr_cand == WILDCARD) {
        cand[i % len] = curr_code;
        return true;
    }

    return false;
}

bool _check_candidate_all(char * cand, char * code, unsigned int len, size_t last);

unsigned int _next_candidate(char * cand, char * code, unsigned int len, size_t i) {
    unsigned int new_len = len + 1;

    while (true) {
        strncpy(cand, code, new_len);
        if (_check_candidate_all(cand, code, new_len, i)) {
            break;
        }
        // printf("try new (%s)\n", cand);
        new_len++;
    }

    // printf("switch to next (%s) w/ len %u\n", cand, new_len);

    return new_len;
}

bool _check_candidate_all(char * cand, char * code, unsigned int len, size_t last) {
    // printf("checking all\n");
    bool valid = true;
    for (size_t i=0; i<=last; i++) {
        if (code[i] == '\n') {break;}

        valid &= _check_candidate_i(cand, code, len, i);
        if (!valid) {return false;}
    }
    return true;
}

size_t code_len(char * code);

unsigned int count_big_instruction(size_t n, char * filepath) {
    char ** codes = NULL;
    size_t num_codes = _read_codes(&codes, n, filepath);

    char * giant_code = malloc(sizeof(char) * MAX_CODE_LEN * n);
    if (!giant_code) {_free_codes(codes, n); return 0;}
    size_t giant_code_len = 0;
    size_t curr_code_len = 0;

    for (size_t i=0; i<num_codes; i++) {
        curr_code_len = code_len(codes[i]);
        strncpy(&(giant_code[giant_code_len]), codes[i], curr_code_len);
        giant_code_len += curr_code_len;
    }
    _free_codes(codes, num_codes);

    giant_code[giant_code_len] = '\n';
    giant_code_len++;

    unsigned int out = _find_instruction_len(giant_code, giant_code_len);

    free(giant_code);
    return out;
}

size_t code_len(char * code) {
    size_t len = 0;
    while (true) {
        if (code[len] == '\n') {return len;}
        if (len == MAX_CODE_LEN) {perror("no terminus found in code_len func\n"); exit(1);}
        len++;
    }
}