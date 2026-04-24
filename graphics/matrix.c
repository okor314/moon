#include <stdio.h>
#include <float.h>
#include <math.h>
#include "matrix.h"

#define MTX_ITEM(row, column) ((row) * 4 + (column))

struct Matrix4x4 createZeroMatrix4x4()
{
    struct Matrix4x4 O;
    for (int i=0; i<4; i++) {
        for (int j=0; j<4; j++) {
            O.data[i][j] = 0;
        }
    }

    return O;
};

struct Matrix4x4 createIdentityMatrix4x4()
{
    struct Matrix4x4 I = createZeroMatrix4x4();
    
    for (int i=0; i<4; i++) {
        I.data[i][i] = 1;
    }

    return I;
};

struct Matrix4x4 createPersProjMatrix(float aspectRatio, float viewAngle, float near, float far)
{
    struct Matrix4x4 P = createZeroMatrix4x4();

    P.data[0][0] = 1 / tan(PI * viewAngle / 180 / 2) / aspectRatio;
    P.data[1][1] = 1 / tan(PI * viewAngle / 180 / 2);
    P.data[2][2] = (float) -far / (far - near);
    P.data[2][3] = (float) -far * near / (far - near);
    P.data[3][2] = -1;

    return P;
};

struct Matrix4x4 createRotationMatrix(float angle, int axis)
{
    struct Matrix4x4 R = createIdentityMatrix4x4();

    float tmp[3][3] = {{0}};

    float angle_rad = PI * angle / 180;
    
    tmp[1][1] = cos(angle_rad);
    tmp[2][2] = cos(angle_rad);    
    tmp[1][2] = -sin(angle_rad);
    tmp[2][1] = sin(angle_rad);
    tmp[0][0] = 1;
  
    
    int new_i, new_j;
    for (int i=0; i<3; i++) {
        for (int j=0; j<3; j++) {
            new_i = i + axis;
            new_j = j + axis    ;
            if (new_i >= 3) new_i %= 3;
            if (new_j >= 3) new_j %= 3;
            
            R.data[new_i][new_j] = tmp[i][j];
        }
    }
    
    return R;
};

struct Matrix4x4 createTranslationMatrix(struct Vector3D vec)
{
    struct Matrix4x4 T = createIdentityMatrix4x4();

    T.data[0][3] = vec.x;
    T.data[1][3] = vec.y;
    T.data[2][3] = vec.z;

    return T;
}

struct Matrix4x4 multiplyMatrix4x4(struct Matrix4x4 *a, struct Matrix4x4 *b)
{
    struct Matrix4x4 result;
    float (*A)[4] = a->data;
    float (*B)[4] = b->data;

    for (int i=0; i<4; i++) {
        for (int j=0; j<4; j++) {
            result.data[i][j] = A[i][0]*B[0][j] + A[i][1]*B[1][j] + A[i][2]*B[2][j] + A[i][3]*B[3][j];
        }
    }

    return result;
};

void copyMatrix(float *sourceData, float *destData, int n)
{
    for(int i=0; i<n*n; i++) {
        *(destData + i) = *(sourceData + i);
    }
};

void switchRows(float *matrixData, int i, int j, int n)
{
    float temp;

    for(int k=0; k<n; k++) {
        temp = *(matrixData + i*n + k);
        *(matrixData + i*n + k) = *(matrixData + j*n + k);  
        *(matrixData + j*n + k) = temp;
    }
};


float det(float *matrixData, int n)
{   
    float matrix[n][n];
    copyMatrix(matrixData, &matrix[0][0], n);

    float determinant = 1.0f;
    int sign = 1;
    int pivot;

    for (int row=0; row<n; row++) {
        // Find row with max value in column
        pivot = row;
        float max_val = fabs(matrix[row][row]);

        for (int i=row+1; i<n; i++) {
            float val = fabs(matrix[i][row]);
            if (val > max_val) {
                pivot = i;
                max_val = val;
            }
        }

        if (max_val < FLT_EPSILON) return 0.0f;

        if (pivot != row) {
            switchRows(&matrix[0][0], pivot, row, n);
            sign *= -1;
        }

        float pivot_val = matrix[row][row];

        for (int i=row+1; i<n; i++) {
            float factor = matrix[i][row] / pivot_val;

            for (int j=row; j<n; j++) {
                matrix[i][j] -= matrix[row][j] * factor;
            }
        }

        determinant *= matrix[row][row];
    }

    return sign*determinant;
};

float minor(float *matrixData, int i, int j, int n)
{
    float minorData[n-1][n-1];
    float *ptr = &minorData[0][0];

    for (int row=0; row<n; row++) {
        for (int col=0; col<n; col++) {
            if (row == i || col == j) continue;

            *ptr = *(matrixData + row*n + col);
            ptr++;
        }
    }
    
    return det(&minorData[0][0], n-1);
};

int invertMatrix(float *sourceData, float *destData, int n)
{
    float d = det(sourceData, n);
    if (d == 0) return 1;

    float matrix[n][n];
    
    for (int i=0; i<n; i++) {
        for (int j=0; j<n; j++) {
            matrix[i][j] = (1 - 2*((i+j)%2)) * minor(sourceData, j, i, n) / d;
        }
    }
    
    copyMatrix(&matrix[0][0], destData, n);
    return 0;
}

void printMatrix(struct Matrix4x4 *matrix)
{
    for (int i=0; i<4; i++) {
        for (int j=0; j<4; j++) {
            printf("%f ", matrix->data[i][j]);
        }
        printf("\n");
    }
}


