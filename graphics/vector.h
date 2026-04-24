#ifndef VECTOR_H
#define VECTOR_H

#include "math_types.h"

struct Vector3D createVector(struct Point3D *start, struct Point3D *end);

struct Vector3D transformVector3D(struct Vector3D *vec, struct Matrix4x4 *matrix);

float dotProduct(struct Vector3D *a, struct Vector3D *b);

struct Vector3D crossProduct(struct Vector3D *a, struct Vector3D *b);

struct Vector3D getNormal(struct Triangle *t, int normalized);

#endif
