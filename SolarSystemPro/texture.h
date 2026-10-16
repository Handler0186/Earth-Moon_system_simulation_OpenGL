#pragma once
#pragma once
#include <iostream>
#include <GL/glut.h>
#include<SOIL2/SOIL2.h>
#include <cmath>

// 自定义球体结构（包含顶点和纹理坐标）
struct TexturedSphere {
    int numVertices;      // 顶点数量
    float* vertices;      // 位置数组 (x,y,z) * numVertices
    float* texCoords;     // 纹理坐标数组 (u,v) * numVertices
    float* normals;       // 法线数组 (x,y,z)
    GLuint textureID;     // 纹理 ID
};

extern TexturedSphere sunSphere;
extern TexturedSphere earthSphere;
extern TexturedSphere moonSphere;

TexturedSphere generateSphere(float radius, int sectors, int stacks);
void drawTexturedSphere(const TexturedSphere& sphere, int sectors, int stacks);
GLuint loadTexture(const char* filepath);