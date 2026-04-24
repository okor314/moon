#include <math.h>
#include "vector.h"


struct Vector3D createVector(struct Point3D *start, struct Point3D *end)
{
    float x, y, z;

    x = end->x - start->x;
    y = end->y - start->y;
    z = end->z - start->z;

    return (struct Vector3D) {x, y, z};
}

struct Vector3D transformVector3D(struct Vector3D *vec, struct Matrix4x4 *matrix)
{
    float (*M)[4] = matrix->data;
    float x, y, z;
    x = M[0][0] * vec->x + M[0][1] * vec->y + M[0][2] * vec->z + M[0][3];
    y = M[1][0] * vec->x + M[1][1] * vec->y + M[1][2] * vec->z + M[1][3];
    z = M[2][0] * vec->x + M[2][1] * vec->y + M[2][2] * vec->z + M[2][3];
    // w = M[3][0] * vec->x + M[3][1] * vec->y + M[3][2] * vec->z + M[3][3];
    
    
    return (struct Vector3D) {x, y, z};
}

float dotProduct(struct Vector3D *a, struct Vector3D *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

struct Vector3D crossProduct(struct Vector3D *a, struct Vector3D *b)
{
    float x, y, z;

    x = a->y * b->z - a->z * b->y;
    y = -a->x * b->z + a->z * b->x;
    z = a->x * b->y - a->y * b->x;

    return (struct Vector3D) {x, y, z};
}

struct Vector3D getNormal(struct Triangle *t, int normalized)
{
    struct Vector3D a = createVector(t->p1, t->p2);
    struct Vector3D b = createVector(t->p2, t->p3);

    struct Vector3D normal = crossProduct(&a, &b);

    if (normalized) {
        float len = sqrt(normal.x*normal.x + normal.y*normal.y + normal.z*normal.z);
        normal.x = normal.x / len;
        normal.y = normal.y / len;
        normal.z = normal.z / len;
    }

    return normal;
}









