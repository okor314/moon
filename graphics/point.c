#include "point.h"

struct Point3D projectPoint3D(struct Point3D *point, struct Matrix4x4 *projectionMatrix)
{
    struct Point3D prjPoint;
    float (*P)[4] = projectionMatrix->data;

    float x, y, z, w;

    x = P[0][0] * point->x + P[0][1] * point->y + P[0][2] * point->z + P[0][3];
    y = P[1][0] * point->x + P[1][1] * point->y + P[1][2] * point->z + P[1][3];
    z = P[2][0] * point->x + P[2][1] * point->y + P[2][2] * point->z + P[2][3];
    w = P[3][0] * point->x + P[3][1] * point->y + P[3][2] * point->z + P[3][3];

    if (w != 1) {
        prjPoint.x = x / w;
        prjPoint.y = y / w;
        prjPoint.z = z / w;
    } else { 
        prjPoint.x = x;
        prjPoint.y = y;
        prjPoint.z = z;
    };

    return prjPoint;
};

struct Point3D transformPoint3D(struct Point3D *point, struct Matrix4x4 *matrix)
{
    float (*P)[4] = matrix->data;
    float x, y, z;
    x = P[0][0] * point->x + P[0][1] * point->y + P[0][2] * point->z + P[0][3];
    y = P[1][0] * point->x + P[1][1] * point->y + P[1][2] * point->z + P[1][3];
    z = P[2][0] * point->x + P[2][1] * point->y + P[2][2] * point->z + P[2][3];
    // w = P[3][0] * point->x + P[3][1] * point->y + P[3][2] * point->z + P[3][3];
    
    
    return (struct Point3D) {x, y, z};
};

struct Point3D convertNDCtoScreen(struct Point3D *point, int width, int height)
{
    float x = (1 + point->x) * width / 2;
    float y = (1 - point->y) * height / 2;

    return (struct Point3D) {x, y, point->z};
};


