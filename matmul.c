#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>



typedef struct {
    int rows;
    int cols;
    int *data;
}mat_t;


void print_mat(mat_t *mat){
    for(int i=0;i<mat->rows;i++){
        for(int j=0;j<mat->cols;j++){
            printf("%d ", mat->data[i*mat->cols+j]);
        }
        printf("\n");

    }

}

mat_t *eye(int dim){
//creates an identity matrix on the heap of dimension dim and returns a pointer to it;

    mat_t *new=malloc(sizeof(mat_t));
    assert(new);
    new->cols=dim;
    new->rows=dim;
    new->data=malloc(dim*dim*sizeof(int));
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
    if(a->cols != b->rows)return NULL;

    mat_t *c = malloc(sizeof(mat_t));
    assert(c);
    c->rows=a->rows;
    c->cols=b->cols;
    c->data=malloc(a->rows*a->cols*sizeof(int));
    assert(c->data);

    
    for(int i=0; i<a->cols;i++){
        for(int j=0;j<b->rows;j++){
            
            c->data[j*c->cols+i]=0;
            
            for(int k=0;k<a->cols;k++){
                c->data[j*c->cols+i]+= (a->data[k*a->cols+i])*(b->data[j*b->cols+k]);
                
            }
            
            

        }
    }
    return c;

}



int main(void){

mat_t a={.rows=2, .cols=2, .data=(int[]){1,2,3,4}};
mat_t b={.rows=2, .cols=2, .data=(int[]){1,2,3,4}};

mat_t cc={.rows=3, .cols=3, .data=(int[]){1,2,3,4,5,6,7,8,9}};

mat_t d={.rows=2, .cols=4, .data=(int[]){1,2,3,4,5,6,7,8}};




/*
        for(int j=0;j<c.cols;j++){
            printf("%d ", c.data[j*c.cols+2]); //prints third column
        };

        for(int j=0;j<c.cols;j++){
            printf("%d ", c.data[2*c.cols+j]); //prints third row
        };




    printf("\n");
*/




mat_t *c = mat_mulalloc(&cc, &cc);
print_mat(c);





return 0;
}