#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "objects.h"
#include "matrix.h"

#define ABS(x) ((x) >= 0) ? (x) : -(x)

struct Matrix4x4 getObjToParentMatrix(struct Object *obj)
{
    struct Matrix4x4 M = createZeroMatrix4x4();
    
    for (int i=0; i<3; i++) {
        M.data[0][i] = obj->axies[i].x;
        M.data[1][i] = obj->axies[i].y;
        M.data[2][i] = obj->axies[i].z;
    }

    M.data[0][3] = obj->position.x;
    M.data[1][3] = obj->position.y;
    M.data[2][3] = obj->position.z;

    M.data[3][3] = 1.0f;

    return M;
}

static int depth(struct Object *obj)
{
    int d = 0;

    while (obj->parent != NULL) {
        obj = obj->parent;
        d++;
    }

    return d;
}

static struct Object* findCommonAncestor(struct Object *a, struct Object *b)
{
    int depth_a = depth(a);
    int depth_b = depth(b);

    while (depth_a != depth_b) {
        if (depth_a > depth_b) {
            a = a->parent;
            depth_a--;
        } else {
            b = b->parent;
            depth_b--;
        }
    }

    while (a != b) {
        a = a->parent;
        b = b->parent;
    }

    return a;
}

struct Matrix4x4 getObjToObjMatrix(struct Object *origin, struct Object *dest)
{
    if (origin == dest) return createIdentityMatrix4x4();
    
    struct Object *global = findCommonAncestor(origin, dest);

    struct Matrix4x4 originToGlobal = createIdentityMatrix4x4();
    struct Matrix4x4 globalToDest = createIdentityMatrix4x4();

    struct Matrix4x4 tmp; 
    while (origin != global) {
        tmp = getObjToParentMatrix(origin);
        originToGlobal = multiplyMatrix4x4(&tmp, &originToGlobal);
        origin = origin->parent;
    }
    
    while (dest != global) {
        tmp = getObjToParentMatrix(dest);
        globalToDest = multiplyMatrix4x4(&tmp, &globalToDest);
        dest = dest->parent;
    }

    invertMatrix(&globalToDest.data[0][0], &globalToDest.data[0][0], 4);
    return multiplyMatrix4x4(&globalToDest, &originToGlobal);
}

void transformObject(struct Object *obj, struct Matrix4x4 *M)
{
    struct Matrix4x4 result = getObjToParentMatrix(obj); 
    result = multiplyMatrix4x4(&result, M);
    for (int i=0; i<3; i++) {
        obj->axies[i].x = result.data[0][i];
        obj->axies[i].y = result.data[1][i];
        obj->axies[i].z = result.data[2][i];
    }

   obj->position.x = result.data[0][3]; 
   obj->position.y = result.data[1][3]; 
   obj->position.z = result.data[2][3]; 
}

struct Mesh createSquare(float a)
{
    struct Mesh square;
    square.n = 2;
    square.triangles = (struct Triangle **) malloc(2*sizeof(struct Triangle *));

    struct Point3D *p1 = malloc(sizeof(struct Point3D));
    struct Point3D *p2 = malloc(sizeof(struct Point3D));
    struct Point3D *p3 = malloc(sizeof(struct Point3D));
    struct Point3D *p4 = malloc(sizeof(struct Point3D));

    *p1 = (struct Point3D) {a/2, a/2, 0};
    *p2 = (struct Point3D) {-a/2, a/2, 0};
    *p3 = (struct Point3D) {-a/2, -a/2, 0};
    *p4 = (struct Point3D) {a/2, -a/2, 0};

    struct Triangle *tr1 = malloc(sizeof(struct Triangle));
    struct Triangle *tr2 = malloc(sizeof(struct Triangle));

    *tr1 = (struct Triangle) {p1, p2, p4};
    *tr2 = (struct Triangle) {p2, p3, p4};

    square.triangles[0] = tr1;
    square.triangles[1] = tr2;

    return square;
}

struct Mesh createCube(float a)
{
    struct Mesh cube;
    cube.n = 12;
    cube.triangles = (struct Triangle **) malloc(cube.n*sizeof(struct Triangle *));
    
    // prefixes d-down, u-up faces of cube
    struct Point3D *pd1 = malloc(sizeof(struct Point3D));
    struct Point3D *pd2 = malloc(sizeof(struct Point3D));
    struct Point3D *pd3 = malloc(sizeof(struct Point3D));
    struct Point3D *pd4 = malloc(sizeof(struct Point3D));
    struct Point3D *pu1 = malloc(sizeof(struct Point3D));
    struct Point3D *pu2 = malloc(sizeof(struct Point3D));
    struct Point3D *pu3 = malloc(sizeof(struct Point3D));
    struct Point3D *pu4 = malloc(sizeof(struct Point3D));

    *pd1 = (struct Point3D) {a/2, a/2, -a/2};
    *pd2 = (struct Point3D) {-a/2, a/2, -a/2};
    *pd3 = (struct Point3D) {-a/2, -a/2, -a/2};
    *pd4 = (struct Point3D) {a/2, -a/2, -a/2};
    *pu1 = (struct Point3D) {a/2, a/2, a/2};
    *pu2 = (struct Point3D) {-a/2, a/2, a/2};
    *pu3 = (struct Point3D) {-a/2, -a/2, a/2};
    *pu4 = (struct Point3D) {a/2, -a/2, a/2};

    struct Triangle *tr1 = malloc(sizeof(struct Triangle));
    struct Triangle *tr2 = malloc(sizeof(struct Triangle));
    struct Triangle *tr3 = malloc(sizeof(struct Triangle));
    struct Triangle *tr4 = malloc(sizeof(struct Triangle));
    struct Triangle *tr5 = malloc(sizeof(struct Triangle));
    struct Triangle *tr6 = malloc(sizeof(struct Triangle));
    struct Triangle *tr7 = malloc(sizeof(struct Triangle));
    struct Triangle *tr8 = malloc(sizeof(struct Triangle));
    struct Triangle *tr9 = malloc(sizeof(struct Triangle));
    struct Triangle *tr10 = malloc(sizeof(struct Triangle));
    struct Triangle *tr11 = malloc(sizeof(struct Triangle));
    struct Triangle *tr12 = malloc(sizeof(struct Triangle));
    
    // bottom face
    *tr1 = (struct Triangle) {pd1, pd4, pd3};
    *tr2 = (struct Triangle) {pd3, pd2, pd1};
    
    // side faces
    *tr3 = (struct Triangle) {pu4, pu3, pd3};
    *tr4 = (struct Triangle) {pd3, pd4, pu4};
    
    *tr5 = (struct Triangle) {pu3, pu2, pd2};
    *tr6 = (struct Triangle) {pd2, pd3, pu3};
    
    *tr7 = (struct Triangle) {pu2, pu1, pd1};
    *tr8 = (struct Triangle) {pd1, pd2, pu2};
    
    *tr9 = (struct Triangle) {pu1, pu4, pd4};
    *tr10 = (struct Triangle) {pd4, pd1, pu1};
    
    // top face
    *tr11 = (struct Triangle) {pu1, pu2, pu3};
    *tr12 = (struct Triangle) {pu3, pu4, pu1};

    cube.triangles[0] = tr1;
    cube.triangles[1] = tr2;
    cube.triangles[2] = tr3;
    cube.triangles[3] = tr4;
    cube.triangles[4] = tr5;
    cube.triangles[5] = tr6;
    cube.triangles[6] = tr7;
    cube.triangles[7] = tr8;
    cube.triangles[8] = tr9;
    cube.triangles[9] = tr10;
    cube.triangles[10] = tr11;
    cube.triangles[11] = tr12;

    return cube;
}

struct Mesh createSphere(float r, int n)
{
    r = ABS(r);
    struct Mesh sphere;
    sphere.n = 4*n*(n+1);
    sphere.triangles = (struct Triangle **) malloc(sphere.n*sizeof(struct Triangle *));
    
    int triCounter = 0;

    struct Point3D *upPole = malloc(sizeof(struct Point3D));
    struct Point3D *downPole = malloc(sizeof(struct Point3D));

    *upPole = (struct Point3D) {0, 0, r}; 
    *downPole = (struct Point3D) {0, 0, -r};
    float theta = 0.0f;
    float phi = 0.0f;
    float dtheta = PI / (n+1);

    struct Point3D *prevLayer[2*n+3];
    struct Point3D *currLayer[2*n+3];
    
    for (int j=0; j<2*n+3; j++) {
        currLayer[j] = upPole;
    }

    for (int i=1; i<n+2; i++) {
        theta += dtheta;
        phi = 0.0f;
        for (int j=0; j<2*n+3; j++) {
            prevLayer[j] = currLayer[j];
            if (i == n+1) {
                currLayer[j] = downPole;
                continue;
            }
        }
            
        for (int j=0; j<2*n+2; j++) {
            currLayer[j] = (struct Point3D *) malloc(sizeof(struct Point3D));
            currLayer[j]->x = r*cos(phi)*sin(theta);
            currLayer[j]->y = r*sin(phi)*sin(theta);
            currLayer[j]->z = r*cos(theta);

            phi += dtheta;
        }
        currLayer[2*n+2] = currLayer[0];
        
        for (int j=0; j<2*n+2; j++) {
            struct Triangle *tr;
            if (i == 1) {
                    tr = (struct Triangle *) malloc(sizeof(struct Triangle));
                    *tr = (struct Triangle) {currLayer[j+1], currLayer[j], prevLayer[j]};
                    sphere.triangles[triCounter++] = tr;        
            }
            else if (i == n+1) {
                    tr = (struct Triangle *) malloc(sizeof(struct Triangle)); 
                    *tr = (struct Triangle) {currLayer[j+1], prevLayer[j], prevLayer[j+1]};
                    sphere.triangles[triCounter++] = tr;        
            }
            else {
                    tr = (struct Triangle *) malloc(sizeof(struct Triangle));
                    *tr = (struct Triangle) {currLayer[j+1], currLayer[j], prevLayer[j]};
                    sphere.triangles[triCounter++] = tr;   

                    tr = (struct Triangle *) malloc(sizeof(struct Triangle));
                    *tr = (struct Triangle) {currLayer[j+1], prevLayer[j], prevLayer[j+1]};
                    sphere.triangles[triCounter++] = tr;        
            }
        }
    }

    return sphere;
}

