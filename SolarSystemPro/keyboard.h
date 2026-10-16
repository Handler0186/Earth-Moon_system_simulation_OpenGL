#pragma once
#pragma once
#include <iostream>
#include <GL/glut.h>
#include<SOIL2/SOIL2.h>
#include <cmath>

//按键状态
extern bool keyState[256];
extern bool specialKeyState[256];

//相机
extern float camAngle;//水平旋转角度
extern float yawAngle;//视线角度，用于旋转，相当于人站的位置不动但头转动了
extern float camRadius;//距离原点的距离
extern float panX;//水平偏移
extern float panZ;//前后偏移
extern float panY;//上下偏移



void keyboardDown(unsigned char key, int x, int y);
void keyboardUp(unsigned char key, int x, int y);
void specialKeysDown(int key, int x, int y);
void specialKeysUp(int key, int x, int y);