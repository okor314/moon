#ifndef OBJECTS_H
#define OBJECTS_H

#include "math_types.h"

struct Mesh {
    int vertex_count;
    struct Point3D *vertices;

    int triangle_count;
    int (*indices)[3];
};

struct Object {
    struct Object *parent;
    struct Vector3D position;
    struct Vector3D axies[3];
    struct Mesh *surface;
};


struct Matrix4x4 getObjToParentMatrix(struct Object *obj);

struct Matrix4x4 getObjToObjMatrix(struct Object *origin, struct Object *dest);

void transformObject(struct Object *obj, struct Matrix4x4 *M);

struct Mesh *squareSurface(float a);

struct Mesh *cubeSurface(float a);

struct Mesh *sphereSurface(float r, int n);

void deleteMesh(struct Mesh *p);

#endif
