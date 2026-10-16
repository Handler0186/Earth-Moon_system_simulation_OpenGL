#include"keyboard.h"

//按键状态
bool keyState[256] = { false };
bool specialKeyState[256] = { false };

//相机
float camAngle = 0.0f;//水平旋转角度
float yawAngle = 0.0f;//视线角度，用于旋转，相当于人站的位置不动但头转动了
float camRadius = 12.0f;//距离原点的距离
float panX = 0.0f;//水平偏移
float panZ = -2.0f;//前后偏移
float panY = 4.0f;//上下偏移

bool isPaused = false;

void keyboardDown(unsigned char key, int x, int y)
{
    keyState[key] = true;

    //不用连续的操作保留在这里
    if (key == '+' || key == '=')//放大
    {
        camRadius -= 0.5f;
        if (camRadius < 0.5f)camRadius = 0.5f;//防止穿模
    }
    if (key == '-' || key == '_')//缩小
    {
        camRadius += 0.5f;
        if (camRadius > 40.0f)camRadius = 40.0f;//限制最远
    }
    if (key == 'r' || key == 'R')//重置视角
    {
        camAngle = 0.0f;
        camRadius = 12.0f;
        panX = 0.0f;
        panZ = -2.0f;
        panY = 4.0f;
        yawAngle = 0.0f;
    }
    glutPostRedisplay();
}

void keyboardUp(unsigned char key, int x, int y)
{
    keyState[key] = false;
}

void specialKeysDown(int key, int x, int y)
{
    specialKeyState[key] = true;
}

void specialKeysUp(int key, int x, int y)
{
    specialKeyState[key] = false;
}