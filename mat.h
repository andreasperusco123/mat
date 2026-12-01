#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <math.h>






typedef struct {
    int rows;
    int cols;
    float *data;
}mat_t;


static inline double mat_get(mat_t *m, int i, int j);


static inline void mat_set(mat_t *m, int i, int j, int value);



void print_mat(mat_t *mat);

mat_t *mat_eye(int dim);



mat_t *mat_mulalloc(mat_t *a, mat_t *b);

void mat_mul(mat_t c, mat_t a, mat_t b);


void mat_mul2(mat_t c, mat_t a, mat_t b);



mat_t *mat_create(int r, int c);


void mat_free(mat_t *m);

mat_t *zeros(int r, int c);


void mat_random_fill(mat_t *m,int max,int seed);

mat_t *mat_random_alloc(int r, int c,int max,int seed);

void mat_copy(mat_t dst, mat_t src);

mat_t *mat_clone(mat_t *src);


void mat_add(mat_t c,mat_t a, mat_t b);

void mat_sub(mat_t c,mat_t a, mat_t b);

mat_t *mat_add_alloc(mat_t *a, mat_t *b);

mat_t *mat_sub_alloc(mat_t *a, mat_t *b);


void mat_scale(float s, mat_t *m);

void mat_transpose(mat_t *m);

int is_float_equal(float a, float b, float abs_tol, float rel_tol);


int mat_equal(mat_t *a, mat_t *b);




