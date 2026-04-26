#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "objects.h"
#include "matrix.h"
#include <string.h>

#define ABS(x) ((x) >= 0) ? (x) : -(x)
#define DOWN(x) (x)
#define UP(x) ((x) + 4)
#define CYCLE(idx, start, end) ((idx) >= end ) ? (start) + (idx) - (end) : (idx)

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

struct Mesh *squareSurface(float a)
{
    struct Mesh *square = malloc(sizeof(struct Mesh));
    square->vertex_count = 4;
    square->triangle_count = 4;
    
    square->vertices = malloc(sizeof(struct Point3D) * square->vertex_count);
    square->indices = malloc(sizeof(int[3]) * square->triangle_count);

    square->vertices[0] = (struct Point3D) {a/2, a/2, 0};
    square->vertices[1] = (struct Point3D) {-a/2, a/2, 0};
    square->vertices[2] = (struct Point3D) {-a/2, -a/2, 0};
    square->vertices[3] = (struct Point3D) {a/2, -a/2, 0};

    int indices[4][3] = {
                        {0, 1, 2}, 
                        {2, 3, 0},
                        {2, 1, 0}, 
                        {0, 3, 2}
    };
    
            
    
    memcpy(square->indices, indices, sizeof(int[3])*square->triangle_count);

    return square;
}

struct Mesh *cubeSurface(float a)
{
    struct Mesh *cube = malloc(sizeof(struct Mesh));
    cube->vertex_count = 8;
    cube->triangle_count = 12; 
    
    cube->vertices = malloc(sizeof(struct Point3D) * cube->vertex_count);
    cube->indices = malloc(sizeof(int[3]) * cube->triangle_count);
    

    cube->vertices[0] = (struct Point3D) {a/2, a/2, -a/2};
    cube->vertices[1] = (struct Point3D) {-a/2, a/2, -a/2};
    cube->vertices[2] = (struct Point3D) {-a/2, -a/2, -a/2};
    cube->vertices[3] = (struct Point3D) {a/2, -a/2, -a/2};
    cube->vertices[4] = (struct Point3D) {a/2, a/2, a/2};
    cube->vertices[5] = (struct Point3D) {-a/2, a/2, a/2};
    cube->vertices[6] = (struct Point3D) {-a/2, -a/2, a/2};
    cube->vertices[7] = (struct Point3D) {a/2, -a/2, a/2};

    int indices[12][3] = {
    // bottom face
        {DOWN(0), DOWN(3), DOWN(2)},
        {DOWN(2), DOWN(1), DOWN(0)},
    // side faces
        {UP(3), UP(2), DOWN(2)},
        {DOWN(2), DOWN(3), UP(3)},

        {UP(2), UP(1), DOWN(1)},
        {DOWN(1), DOWN(2), UP(2)},

        {UP(1), UP(0), DOWN(0)},
        {DOWN(0), DOWN(1), UP(1)},

        {UP(0), UP(3), DOWN(3)},
        {DOWN(3), DOWN(0), UP(0)},

    // top face
        {UP(0), UP(1), UP(2)},
        {UP(2), UP(3), UP(0)}
    }; 

    memcpy(cube->indices, indices, sizeof(int[3])*12);

    return cube;
}

struct Mesh *sphereSurface(float r, int n)
{
    r = ABS(r);
    struct Mesh *sphere = malloc(sizeof(struct Mesh));
    sphere->vertex_count = 2*n*(n-1) + 2;
    sphere->triangle_count = 4*n*(n-1);
    
    sphere->vertices = malloc(sizeof(struct Point3D) * sphere->vertex_count);
    sphere->indices = malloc(sizeof(int[3]) * sphere->triangle_count);

    int pointCounter = 0;
    int triCounter = 0;
    int lcap = 2 * n;   // layer capacity

    float theta = 0.0f;
    float phi = 0.0f;
    float dtheta = PI / n;

    // top pole
    sphere->vertices[0] = (struct Point3D) {0, 0, r};
    
    // populating vertex array
    for (int i=1; i<n; i++) {
        theta += dtheta;
        phi = 0.0f;
        for (int j=0; j<lcap; j++) {
            sphere->vertices[++pointCounter] = (struct Point3D) {r*cos(phi)*sin(theta),
                                                                 r*sin(phi)*sin(theta),
                                                                 r*cos(theta)
                                                                };
            phi += dtheta;
        }
    }

    // down pole
    sphere->vertices[++pointCounter] = (struct Point3D) {0, 0, -r};

    // triangles
    for (int i=1, start=1, end=1+lcap; i<n+1; i++, start+=lcap,  end+=lcap) {
        for (int j=start; j<end; j++, triCounter++) {
             if (i == 1) {
                sphere->indices[triCounter][0] = CYCLE(j, start, end);
                sphere->indices[triCounter][1] = CYCLE(j+1, start, end);
                sphere->indices[triCounter][2] = 0;
            }
            else if (i == n) {
                sphere->indices[triCounter][0] = pointCounter;
                sphere->indices[triCounter][1] = CYCLE(j, start-lcap, end-lcap);
                sphere->indices[triCounter][2] = CYCLE(j-1, start-lcap, end-lcap);
            }
            else {
                sphere->indices[triCounter][0] = CYCLE(j, start, end);
                sphere->indices[triCounter][1] = CYCLE(j+1, start, end);
                sphere->indices[triCounter][2] = CYCLE(j-lcap, start-lcap, end-lcap);
                triCounter++;
                sphere->indices[triCounter][0] = CYCLE(j-lcap, start-lcap, end-lcap);
                sphere->indices[triCounter][1] = CYCLE(j+1, start, end);
                sphere->indices[triCounter][2] = CYCLE(j+1-lcap, start-lcap, end-lcap);
            }

        }
    
    }



    return sphere;
}

void deleteMesh(struct Mesh *p) 
{
    if (p != NULL) {
    free(p->vertices);
    free(p->indices);
    free(p);
    }
}
