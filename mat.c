
#include <stdlib.h>
#include <assert.h>
#include <math.h>
#include "mat.h"






static inline double mat_get(mat_t *m, int i, int j){
    return m->data[i*m->cols+j];
}

static inline void mat_set(mat_t *m, int i, int j, int value){
    m->data[i*m->cols + j]=value;
}


void print_mat(mat_t *mat){
    assert(mat);
    for(int i=0;i<mat->rows;i++){
        for(int j=0;j<mat->cols;j++){
            printf("%lf ", mat->data[i*mat->cols+j]);
        }
        printf("\n");

    }

}

mat_t *mat_eye(int dim){
//creates an identity matrix on the heap of dimension dim and returns a pointer to it;

    mat_t *new=malloc(sizeof(mat_t));
    assert(new);
    new->cols=dim;
    new->rows=dim;
    new->data=malloc(dim*dim*sizeof(float));
    assert(new->data);


    for(int i=0;i<new->rows;i++){
            for(int j=0;j<new->cols;j++){
                if(i==j){
                    new->data[i*new->cols+j]=1;
                }
                else{
                    new->data[i*new->cols+j]=0;
                }    
    }
    }
    return new;
}



mat_t *mat_mulalloc(mat_t *a, mat_t *b){
    //returns pointer to newly allocated matrix AB, or null if cannot be multiplied
    if(a->cols != b->rows){
        printf("invalid matrix sizes for multiplication");
        return NULL;
    }

    mat_t *c = malloc(sizeof(mat_t));
    assert(c);
    c->rows=a->rows;
    c->cols=b->cols;
    c->data=malloc(a->rows*a->cols*sizeof(int));
    assert(c->data);

    
    for(int i=0; i<a->rows;i++){
        for(int j=0;j<b->cols;j++){           
            c->data[i*c->cols+j]=0.0;          
                for(int k=0;k<a->cols;k++){
                c->data[i*c->cols+j]+= (a->data[i*a->cols+k])*(b->data[k*b->cols+j]);               
            }

        }
    }
    return c;

}


void mat_mul(mat_t c, mat_t a, mat_t b){
    //muls c=a*b, with local copies not pointers. 
    //user must take care to have C correctly defined 

    for(int i=0; i<a.rows;i++){
        for(int j=0;j<b.cols;j++){           
            c.data[i*c.cols+j]=0.0;          
                for(int k=0;k<a.cols;k++){
                c.data[i*c.cols+j]+= (a.data[i*a.cols+k])*(b.data[k*b.cols+j]);               
            }

        }
    }


}


void mat_mul2(mat_t c, mat_t a, mat_t b){
    //muls c=a*b, with local copies not pointers. 
    //user must take care to have C correctly defined 
    float avalue;
    for(int i=0; i<a.rows;i++){
        for(int t=0;t<b.cols;t++){
            c.data[i*c.cols+t]=0;
        }
        for(int k=0;k<a.cols;k++){
            avalue=a.data[i*a.cols+k];
            for(int j=0;j<b.cols;j++){
                c.data[i*c.cols+j]+= (avalue)*(b.data[k*b.cols+j]);
            }
        }
}
}




mat_t *mat_create(int r, int c){
    //allocates a mat to heap, or returns NULL if it cant
    mat_t *new = malloc(sizeof(mat_t));
    assert(new);
    new->rows=r;
    new->cols=c;

    new->data=malloc(r*c*sizeof(float));
    assert(new->data);

    return new;
}

void mat_free(mat_t *m){
    free(m->data);
    free(m);
}

mat_t *zeros(int r, int c){
    //allocates a 0 matrix of size r,c returns null if unsuccesfull

    mat_t *new = malloc(sizeof(mat_t));
    assert(new);
    new->rows=r;
    new->cols=c;

    new->data=malloc(r*c*sizeof(float));
    assert(new->data);

    for(int i=0; i<(r*c);i++){
        new->data[i]=0.0;
    }

    return new;
}


void mat_random_fill(mat_t *m,int max,int seed){
    srand(seed);
    int size=m->cols*m->rows;

    for(int i=0;i<size;i++){
        m->data[i]=(float)rand()/(float)RAND_MAX + rand()%max;
    }
}

mat_t *mat_random_alloc(int r, int c,int max,int seed){
    mat_t *new = malloc(sizeof(mat_t));
    assert(new);
    new->rows=r;
    new->cols=c;
    int size=r*c;
    new->data=malloc(size*sizeof(float));
    assert(new->data);

    srand(seed);

    for(int i=0;i<size;i++){
        new->data[i]=(float)rand()/(float)RAND_MAX + rand()%max;
    }

    return new;

}

void mat_copy(mat_t dst, mat_t src){
    dst.rows=src.rows;
    dst.cols=src.cols;

    for(int i=0; i<(src.rows*src.cols);i++){
        dst.data[i]=src.data[i];
    }
}

mat_t *mat_clone(mat_t *src){
    mat_t *new = malloc(sizeof(mat_t));
    assert(new);
    new->rows=src->rows;
    new->cols=src->cols;
    int size=src->rows*src->cols;
    new->data=malloc(size*sizeof(float));
    assert(new->data);
 
    for(int i=0; i<(src->rows*src->cols);i++){
        new->data[i]=src->data[i];
    }

    return new;

}


void mat_add(mat_t c,mat_t a, mat_t b){
    //c=a+b
    //user must take care that a,b,c are properly defined
    int size=a.rows*a.cols;

    for(int i=0;i<size;i++){
        c.data[i]=a.data[i]+b.data[i];
    }

}

void mat_sub(mat_t c,mat_t a, mat_t b){
    //c=a-b
    //user must take care that a,b,c are properly defined
    int size=a.rows*a.cols;

    for(int i=0;i<size;i++){
        c.data[i]=a.data[i]-b.data[i];
    }

}

mat_t *mat_add_alloc(mat_t *a, mat_t *b){

    if(a->rows != b->rows || a->cols != b->cols){
        return NULL;
    }

    mat_t *new = malloc(sizeof(mat_t));
    assert(new);
    new->rows=a->rows;
    new->cols=a->cols;
    int size=a->rows*a->cols;
    new->data=malloc(size*sizeof(float));
    assert(new->data);

    for(int i=0;i<size;i++){
        new->data[i]=a->data[i]+b->data[i];
    }

    return new;
}

mat_t *mat_sub_alloc(mat_t *a, mat_t *b){

    if(a->rows != b->rows || a->cols != b->cols){
        return NULL;
    }

    mat_t *new = malloc(sizeof(mat_t));
    assert(new);
    new->rows=a->rows;
    new->cols=a->cols;
    int size=a->rows*a->cols;
    new->data=malloc(size*sizeof(float));
    assert(new->data);

    for(int i=0;i<size;i++){
        new->data[i]=a->data[i]-b->data[i];
    }

    return new;
}


void mat_scale(float s, mat_t *m){
    //scales m by s.

    int size=m->cols*m->rows;

    for(int i=0; i<size;i++){
        m->data[i]*=s;
    }
        

}

void mat_transpose(mat_t *m){
    mat_t temp;
    temp.rows=m->cols;
    temp.cols=m->rows;

    for(int i=0;i<m->rows;i++){
        for(int j=0;j<m->cols;j++){
            temp.data[j*temp.cols+i]=m->data[i*m->cols+j];
        }
    }

    m->cols=temp.cols;
    m->rows=temp.rows;

    for(int i=0;i<temp.cols*temp.rows;i++){
        m->data[i]=temp.data[i];
    }


}

int is_float_equal(float a, float b, float abs_tol, float rel_tol){
    //returns 1 if equal, 0 if not

    if(a==b) return 1;

    float diff =fabsf(a-b);
    float scale=fmaxf(fabsf(a),fabsf(b));
    
    return diff <= fmaxf(abs_tol, rel_tol * scale);
}


int mat_equal(mat_t *a, mat_t *b){
    float abs_tol = 1e-5;
    float rel_tol = 1e-6;

    if(a->rows != b->rows || a->cols != b->cols){
        return 0;
    }

    for(int i=0; i< a->rows*a->cols;i++){
        if(is_float_equal(a->data[i], b->data[i], abs_tol, rel_tol)==0){
            return 0;
        }
    }
    return 1;

}




