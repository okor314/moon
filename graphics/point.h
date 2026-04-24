#ifndef POINT_H
#define POINT_H

#include "math_types.h"

struct Point3D projectPoint3D(struct Point3D *point, struct Matrix4x4 *projectionMatrix);

struct Point3D transformPoint3D(struct Point3D *point, struct Matrix4x4 *matrix);

struct Point3D convertNDCtoScreen(struct Point3D *point, int width, int height);

#endif
