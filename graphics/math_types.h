#ifndef MATH_TYPES_H
#define MATH_TYPES_H

#define PI 3.14159

struct Point3D {
    float x;
    float y;
    float z;
};

struct Vector3D {
    float x;
    float y;
    float z;
};

struct Triangle {
    struct Point3D *p1;
    struct Point3D *p2;
    struct Point3D *p3;
};

struct Matrix4x4 {
    float data[4][4];
};

#endif
