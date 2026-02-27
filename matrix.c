#include "matrix.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

//create the matrix and set all the cells to zero
MatrixStatus matrix_create(Matrix* m , size_t row,size_t column){
    
    if(m == NULL)return MATRIX_ERR_NULL_STRUCT;
    if(row==0 || column==0){
        m->row = 0;
        m->column=0;
        m->data = NULL;
        return MATRIX_ERR_DIM;
    }
    m->row = row;
    m->column = column;
    m->data = (double*)calloc(row*column,sizeof(double));
    if(m->data == NULL){
        return MATRIX_ERR_MEM_ALLOC;
    }
    return MATRIX_SUCCESS; 
}
void matrix_free(Matrix *m){
    if(m ==NULL)return;
    if(m->data !=NULL)free(m->data);
    m->data =NULL;
    m->row = 0;
    m->column = 0;
}
void matrix_print(Matrix *m){
    
    if (m==NULL || m->data ==NULL)return;
    size_t product =  m->column * m->row ;
    for (size_t i =0; i<product;i++){
        printf(" %.2f ",m->data[i]);
        if ((i+1) % m->column ==0 ){
            printf("\n");
        }
    }
}
MatrixStatus matrix_set(Matrix *m,size_t row,size_t column, double value){
    if (m == NULL) return MATRIX_ERR_NULL_STRUCT;
    if(m->data == NULL)return MATRIX_ERR_UNINITIALIZED;
    if (column >=m->column || row >= m->row)return MATRIX_ERR_DIM; // coordinates are not valid
    size_t i = (row * m->column) + column;
    m->data[i] =value;
    return MATRIX_SUCCESS; // value set correctly
    
}

double matrix_get(Matrix *m, size_t row,size_t column,MatrixStatus* status){
    
    if (m == NULL){
        if(status)*status = MATRIX_ERR_NULL_STRUCT; // struct pointer does not exist
        return 0.0; 
    }
    if(m->data ==NULL ){
        if(status)*status = MATRIX_ERR_UNINITIALIZED;
        return 0.0;
    }
    if (column >=m->column || row >= m->row){
        if(status)*status = MATRIX_ERR_DIM; // coordinates are not valid
        return 0.0;
    } 
    if(status)*status =MATRIX_SUCCESS; // Matrix element found correctly
    size_t i = (row * m->column) +column ;
    return m->data[i];
}
MatrixStatus matrix_set_identity(Matrix *m){
    if(m==NULL)return MATRIX_ERR_NULL_STRUCT;
    if(m->data == NULL) return MATRIX_ERR_UNINITIALIZED;
    if(m->column == m->row){
        memset(m->data,0,sizeof(double)*m->row*m->column); // set all the cells of the matrix to zero 
        for(size_t i =0 ; i<m->row;i++){
            matrix_set(m,i,i,1); 
        }            
        return MATRIX_SUCCESS;    
    }
    return MATRIX_ERR_DIM; // the given matrix is not a square matrix
    
}
MatrixStatus matrix_product_by_scalar(Matrix *m,double scalar){
    if(m==NULL)return MATRIX_ERR_NULL_STRUCT; // struct pointer does not exist
    if(m->data == NULL) return MATRIX_ERR_UNINITIALIZED; //Matrix is not intialized
    for(size_t i = 0 ;i<m->column*m->row ;i++){
        m->data[i]*=scalar;
    }
    return MATRIX_SUCCESS;
}
//result matrix should be already created and initialized
MatrixStatus matrix_add(Matrix *m1,Matrix *m2, Matrix *result){
    if(m1 == NULL || m2 ==NULL || result ==NULL)return MATRIX_ERR_NULL_STRUCT;
    if(m1->data ==NULL || m2->data ==NULL || result->data == NULL)return MATRIX_ERR_UNINITIALIZED;
    if(m1->row!=m2->row || m1->column!=m2->column || result->column != m1->column || result->row != m1->row)return MATRIX_ERR_DIM;
    for(size_t i =0;i<(m1->column * m1->row);i++){
        result->data[i] = m1->data[i]+m2->data[i];
    }
    return MATRIX_SUCCESS;
}
MatrixStatus matrix_product(const Matrix *m1,const Matrix *m2, Matrix *result){
    double dotproduct ;
    size_t m1_i,m2_i,result_i;
    if(m1 == NULL || m2 ==NULL || result ==NULL)return MATRIX_ERR_NULL_STRUCT;
    if(m1->data ==NULL || m2->data ==NULL || result->data == NULL)return MATRIX_ERR_UNINITIALIZED;
    // m1 [a x b]  , m2[c x d], if (b == c) => result [a x d]  
    if(m1->column != m2->row || result->row != m1->row || result->column != m2->column)return MATRIX_ERR_DIM;
    for(size_t i = 0 ; i<result->row;i++){
        for(size_t j = 0; j<result->column;j++){
            dotproduct = 0;
            for(size_t k = 0 ;k<m1->column;k++){
                m1_i = i*m1->column + k;
                m2_i = k*m2->column + j;
                dotproduct += m1->data[m1_i] * m2->data[m2_i];
            }
            result_i = i * result->column + j;
            result->data[result_i] = dotproduct;
        }
    }
    return MATRIX_SUCCESS;
}


