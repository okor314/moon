#ifndef OBJECTS_H
#define OBJECTS_H

#include "math_types.h"

struct Mesh {
    int n;
    struct Triangle **triangles;
};

struct Object {
    struct Object *parent;
    struct Vector3D position;
    struct Vector3D axies[3];
    struct Mesh surface;
};


struct Matrix4x4 getObjToParentMatrix(struct Object *obj);

struct Matrix4x4 getObjToObjMatrix(struct Object *origin, struct Object *dest);

void transformObject(struct Object *obj, struct Matrix4x4 *M);

struct Mesh createSquare(float a);

struct Mesh createCube(float a);

struct Mesh createSphere(float r, int n);

#endif
