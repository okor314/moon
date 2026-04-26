#include "SDL2/SDL.h"
#include "objects.h"
#include "matrix.h"
#include "point.h"
#include "vector.h"
#define VIEW_ANGLE 120
#define Z_NEAR 1
#define Z_FAR 10
#define SCREEN_HEIGHT 500
#define SCREEN_WIDTH 800

void displayObject(SDL_Renderer *renderer, struct Object *obj, struct Object *camera)
{
    SDL_RenderClear(renderer);
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    
    struct Mesh *objSurf = obj->surface;
    struct Triangle triangle;
    struct Point3D p1, p2, p3;
    struct Matrix4x4 pMatrix = createPersProjMatrix((float)SCREEN_WIDTH/SCREEN_HEIGHT, 
                                                    VIEW_ANGLE,
                                                    Z_NEAR, Z_FAR);
    struct Matrix4x4 objToCamera = getObjToObjMatrix(obj, camera);
    pMatrix = multiplyMatrix4x4(&pMatrix, &objToCamera);

    struct Vector3D normal, normalInView, viewVector;

    for (int i=0; i<objSurf->triangle_count; i++) {
        triangle.p1 = &objSurf->vertices[objSurf->indices[i][0]];
        triangle.p2 = &objSurf->vertices[objSurf->indices[i][1]];
        triangle.p3 = &objSurf->vertices[objSurf->indices[i][2]];
        struct Point3D tmp;
        
        normal = getNormal(&triangle, 1);
        normalInView.x = objToCamera.data[0][0]*normal.x + objToCamera.data[0][1]*normal.y + objToCamera.data[0][2]*normal.z;
        normalInView.y = objToCamera.data[1][0]*normal.x + objToCamera.data[1][1]*normal.y + objToCamera.data[1][2]*normal.z;
        normalInView.z = objToCamera.data[2][0]*normal.x + objToCamera.data[2][1]*normal.y + objToCamera.data[2][2]*normal.z;
        
        tmp = projectPoint3D(triangle.p1, &objToCamera);
        viewVector = (struct Vector3D) {tmp.x, tmp.y, tmp.z};

        if (dotProduct(&normalInView, &viewVector) > 0.0f) continue;

        p1 = projectPoint3D(triangle.p1, &pMatrix);
        p2 = projectPoint3D(triangle.p2, &pMatrix);
        p3 = projectPoint3D(triangle.p3, &pMatrix);

        p1 = convertNDCtoScreen(&p1, SCREEN_WIDTH, SCREEN_HEIGHT);
        p2 = convertNDCtoScreen(&p2, SCREEN_WIDTH, SCREEN_HEIGHT);
        p3 = convertNDCtoScreen(&p3, SCREEN_WIDTH, SCREEN_HEIGHT);
        
        SDL_RenderDrawLine(renderer, p1.x, p1.y, p2.x, p2.y);
        SDL_RenderDrawLine(renderer, p3.x, p3.y, p2.x, p2.y);
        SDL_RenderDrawLine(renderer, p1.x, p1.y, p3.x, p3.y);
    /*SDL_RenderPresent(renderer);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_Delay(500);
    SDL_RenderClear(renderer);
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    */}

    SDL_RenderPresent(renderer);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
};


int main()
{
    printf("1\n");
    struct Object world;
    struct Object camera = {&world, (struct Vector3D) {0, 0, 0},
                            {
                            (struct Vector3D) {1, 0, 0},
                            (struct Vector3D) {0, 1, 0},
                            (struct Vector3D) {0, 0, -1}
                            } };
    printf("1\n");
    struct Object obj = {
        &world,
        (struct Vector3D) {0, 0, 6},
        {    
        (struct Vector3D) {1, 0, 0},
        (struct Vector3D) {0, 1, 0},
        (struct Vector3D) {0, 0, 1}
        },
        sphereSurface(7, 3)
    };
    printf("2\n");
/*
    struct Object obj2 = obj;
    obj2.parent = &obj;
    obj2.position = (struct Vector3D) {0, 2, 0};
*/   
    struct Matrix4x4 R, Rx, Ry, Rz, I;

    Rx = createRotationMatrix(0.05, 0);
    Ry = createRotationMatrix(0.05, 1);
    Rz = createRotationMatrix(0.05, 2);
    R = multiplyMatrix4x4(&Rz, &Rx);
    I = createIdentityMatrix4x4();

    
    transformObject(&obj, &I);
    
    struct Vector3D t = {0.005, 0, 0};
    //struct Matrix4x4 T = createTranslationMatrix(t);
    //R = multiplyMatrix4x4(&T, &R);
    

    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("pupupu", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, SCREEN_WIDTH, SCREEN_HEIGHT, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, 0);

    for (int i=0; i<10000; i++) {
    transformObject(&obj, &Ry);

    displayObject(renderer, &obj, &camera);
    //displayObject(renderer, &obj2, &camera);
    //struct Matrix4x4 M = getObjToObjMatrix(&obj, &camera);
    //displayMatrix(&R);
    }
    SDL_Delay(2000);
    deleteMesh(obj.surface);
    return 0;
}
int foo()
{   
    /*
    float ratio = SCREEN_WIDTH / SCREEN_HEIGHT;
    struct Matrix4x4 P = createPersProjMatrix(ratio, VIEW_ANGLE, Z_NEAR, Z_FAR);
    */
    float phi = 0.10;
    struct Matrix4x4 R = createRotationMatrix(phi, 2);
    printf("%f\n", det(&R.data[0][0], 4));
    struct Matrix4x4 T = createIdentityMatrix4x4();
    T.data[0][3] = 0.005;
    invertMatrix(&R.data[0][0], &R.data[0][0], 4);
    //R = multiplyMatrix4x4(&R, &T);
    
    printMatrix(&R);
    /*
    struct Point3D p1 = {-1, -1, -4};
    struct Point3D p2 = {-1, 1, -4};
    struct Point3D p3 = {1, 1, -4};
    struct Point3D p4 = {1, -1, -4};
    
    struct Triangle tr1 = {&p1, &p2, &p3};
    struct Triangle tr2 = {&p3, &p4, &p1};

    struct Triangle *triangles[2] = {&tr1, &tr2};

    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("pupupu", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, SCREEN_WIDTH, SCREEN_HEIGHT, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, 0);
    
    for (int i=0; i<3000; i++) {
        p1 = transformPoint3D(&p1, &R);
        p2 = transformPoint3D(&p2, &R);
        p3 = transformPoint3D(&p3, &R);
        p4 = transformPoint3D(&p4, &R);

   
    displayTriangles(renderer, triangles, 2);
    //SDL_Delay(100);
    }
   */ 
    SDL_Delay(5000);
    
    return 0;
}    


