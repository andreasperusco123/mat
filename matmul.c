#include <stdio.h>
#include <stdlib.h>
#include <assert.h>



typedef struct {
    int rows;
    int cols;
    float *data;
}mat_t;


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

    new->data=malloc(r*c*sizeof(double));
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

    new->data=malloc(r*c*sizeof(double));

    for(int i=0; i<(r*c);i++){
        new->data[i]=0;
    }


}







int main(void){





return 0;
}