#ifndef MATRIX_H
#define MATRIX_H

#include "math_types.h"

struct Matrix4x4 createZeroMatrix4x4();

struct Matrix4x4 createIdentityMatrix4x4();

struct Matrix4x4 createPersProjMatrix(float aspectRatio, float viewAngle, float near, float far);

struct Matrix4x4 createRotationMatrix(float angle, int axis);

struct Matrix4x4 createTranslationMatrix(struct Vector3D vec);

struct Matrix4x4 multiplyMatrix4x4(struct Matrix4x4 *a, struct Matrix4x4 *b);

void copyMatrix(float *sourceData, float *destData, int n);

void switchRows(float *matrixData, int i, int j, int n);

float det(float *matrixData, int n);

float minor(float *matrixData, int i, int j, int n);

int invertMatrix(float *sourceData, float *destData, int n);

void printMatrix(struct Matrix4x4 *matrix);

#endif
