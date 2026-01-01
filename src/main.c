#include <stdio.h>
#include <stdlib.h>
#include <raylib.h>
#include <math.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define ANGULAR_VELOCITY PI/2
#define FPS 60

typedef struct {
    Vector3 pos;

} Node;

Node *square;

Node **cube;


void drawNode(Node node);
Vector3 transformCoordinates(float x, float y, float z);
void initSquare();
void connectNode(Node n1, Node n2);


void drawNode(Node node) {
    float xp = node.pos.x/node.pos.z;
    float yp = node.pos.y/node.pos.z;

    Vector3 vert = transformCoordinates(xp, yp, node.pos.z);
    // BeginDrawing();
    ClearBackground(WHITE);
    // DrawRectangle(vert.x, vert.y, 5,5, GREEN);
    DrawCircleV((Vector2){vert.x,vert.y},2,GREEN);
    // EndDrawing();
}

void connectNode(Node n1, Node n2) {
    float xp1 = n1.pos.x/n1.pos.z;
    float yp1 = n1.pos.y/n1.pos.z;

    float xp2 = n2.pos.x/n2.pos.z;
    float yp2 = n2.pos.y/n2.pos.z;

    Vector3 vert1 = transformCoordinates(xp1, yp1,n1.pos.z);
    Vector3 vert2 = transformCoordinates(xp2, yp2, n2.pos.z);

    DrawLine(vert1.x,vert1.y,vert2.x,vert2.y,GREEN);

}

void drawCube(Node **cube) {
    ClearBackground(WHITE);
    for(int i = 0; i < 2; i++) {
        for(int j = 0; j < 4; j++) {
            // drawNode(cube[i][j]);
            connectNode(cube[i][j],cube[i][(j+1)%4]);
            if(!i) connectNode(cube[i][j],cube[i+1][j]);
        }
       
    }    



}

Vector3 transformCoordinates(float x, float y, float z) {
    Vector3 transformed = (Vector3){((x+1)*WINDOW_WIDTH/2), ((y+1)*WINDOW_HEIGHT/2), z};
    return transformed;
}

void initSquare() {
    square = malloc(sizeof(Node) * 4);
    square[0].pos = (Vector3){-.25,-.25,2};
    square[1].pos = (Vector3){-.25,.25,2};
    square[2].pos = (Vector3){.25,.25,2};
    square[3].pos = (Vector3){.25,-.25,2};
}

void initCube() {
    cube = malloc(2 * sizeof(Node*));
    
    cube[0] = malloc(4 * sizeof(Node));
    cube[1] = malloc(4 * sizeof(Node));

    float l = .5;


    cube[0][0].pos = (Vector3){-.25,-.25,2};
    cube[0][1].pos = (Vector3){-.25,.25,2};
    cube[0][2].pos = (Vector3){.25,.25,2};
    cube[0][3].pos = (Vector3){.25,-.25,2};

    cube[1][0].pos = (Vector3){-.25,-.25,2+l};
    cube[1][1].pos = (Vector3){-.25,.25,2+l};
    cube[1][2].pos = (Vector3){.25,.25,2+l};
    cube[1][3].pos = (Vector3){.25,-.25,2+l};

}

void rotateCubeY(Node*** cube, float angle) {
    float dz = 2.25;
    float s = sin(angle);
    float c = cos(angle);

    for(int i = 0; i < 2; i++) {
        for(int j = 0; j < 4; j++) {
            float x = (*cube)[i][j].pos.x;
            float z = (*cube)[i][j].pos.z - dz;

            float xp = x*c - z*s;
            float zp = z*c + x*s;
            (*cube)[i][j].pos.x = xp;
            (*cube)[i][j].pos.z = zp + dz;
        }
    }


}

int main() {

    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Cube");
    SetTargetFPS(FPS);

    float dt = 1.0/FPS;

    // initSquare();
    initCube();
    rotateCubeY(&cube,PI/4);

    // float theta = 0;

    while (!WindowShouldClose()) {
        rotateCubeY(&cube,dt * ANGULAR_VELOCITY);
        BeginDrawing();
        // drawNode(node);
        drawCube(cube);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}   