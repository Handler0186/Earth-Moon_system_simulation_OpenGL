#include"texture.h"

TexturedSphere sunSphere;
TexturedSphere earthSphere;
TexturedSphere moonSphere;


TexturedSphere generateSphere(float radius, int sectors, int stacks) {
    TexturedSphere sphere;
    sphere.numVertices = (stacks + 1) * (sectors + 1);
    sphere.vertices = new float[sphere.numVertices * 3];
    sphere.normals = new float[sphere.numVertices * 3];   // 分配法线内存
    sphere.texCoords = new float[sphere.numVertices * 2];

    int index = 0;
    for (int i = 0; i <= stacks; ++i) {
        float V = (float)i / stacks;
        float phi = V * 3.14159f;
        for (int j = 0; j <= sectors; ++j) {
            float U = (float)j / sectors;
            float theta = U * 2.0f * 3.14159f;

            // 位置
            float x = radius * sin(phi) * cos(theta);
            float y = radius * cos(phi);
            float z = radius * sin(phi) * sin(theta);

            sphere.vertices[index * 3 + 0] = x;
            sphere.vertices[index * 3 + 1] = y;
            sphere.vertices[index * 3 + 2] = z;

            // ⭐ 法线：对于标准球体，法线方向就是位置方向（归一化后）
            // 因为圆心在原点，所以法线 = (x,y,z) / radius
            sphere.normals[index * 3 + 0] = x / radius;
            sphere.normals[index * 3 + 1] = y / radius;
            sphere.normals[index * 3 + 2] = z / radius;

            // 纹理坐标
            sphere.texCoords[index * 2 + 0] = U;
            sphere.texCoords[index * 2 + 1] = V;

            index++;
        }
    }
    sphere.textureID = 0;
    return sphere;
}


void drawTexturedSphere(const TexturedSphere& sphere, int sectors, int stacks) {
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, sphere.textureID);

    for (int i = 0; i < stacks; ++i) {
        for (int j = 0; j < sectors; ++j) {
            int p0 = i * (sectors + 1) + j;
            int p1 = i * (sectors + 1) + (j + 1);
            int p2 = (i + 1) * (sectors + 1) + j;
            int p3 = (i + 1) * (sectors + 1) + (j + 1);

            glBegin(GL_TRIANGLES);
            // 三角形1 (p0, p1, p2)
            glTexCoord2fv(sphere.texCoords + p0 * 2);
            glNormal3fv(sphere.normals + p0 * 3);  // ⭐ 加上法线
            glVertex3fv(sphere.vertices + p0 * 3);

            glTexCoord2fv(sphere.texCoords + p1 * 2);
            glNormal3fv(sphere.normals + p1 * 3);  // ⭐ 加上法线
            glVertex3fv(sphere.vertices + p1 * 3);

            glTexCoord2fv(sphere.texCoords + p2 * 2);
            glNormal3fv(sphere.normals + p2 * 3);  // ⭐ 加上法线
            glVertex3fv(sphere.vertices + p2 * 3);

            // 三角形2 (p1, p3, p2)
            glTexCoord2fv(sphere.texCoords + p1 * 2);
            glNormal3fv(sphere.normals + p1 * 3);  // ⭐ 加上法线
            glVertex3fv(sphere.vertices + p1 * 3);

            glTexCoord2fv(sphere.texCoords + p3 * 2);
            glNormal3fv(sphere.normals + p3 * 3);  // ⭐ 加上法线
            glVertex3fv(sphere.vertices + p3 * 3);

            glTexCoord2fv(sphere.texCoords + p2 * 2);
            glNormal3fv(sphere.normals + p2 * 3);  // ⭐ 加上法线
            glVertex3fv(sphere.vertices + p2 * 3);
            glEnd();
        }
    }

    glBindTexture(GL_TEXTURE_2D, 0);
    glDisable(GL_TEXTURE_2D);
}

// 1. 完整的函数定义（放在 display 函数之前或 main 之前）
GLuint loadTexture(const char* filepath) {
    GLuint texID = SOIL_load_OGL_texture(
        filepath,
        SOIL_LOAD_AUTO,
        SOIL_CREATE_NEW_ID,
        SOIL_FLAG_INVERT_Y | SOIL_FLAG_TEXTURE_REPEATS
    );
    if (texID == 0) {
        std::cout << "加载纹理失败: " << filepath << "，错误: " << SOIL_last_result() << std::endl;
        return 0;
    }
    glBindTexture(GL_TEXTURE_2D, texID);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);
    return texID;
}