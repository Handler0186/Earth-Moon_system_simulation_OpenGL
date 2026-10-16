//角度单位全为°
//每30秒模拟一年，屏幕刷新率为144HZ


#include <iostream>
#include <GL/glut.h>
#include<SOIL2/SOIL2.h>
#include <cmath>

#include"texture.h"
#include"keyboard.h"

GLuint bgTextureID = 0;   // 背景纹理ID

float earthAngle = 0.0f;        //地球公转角度
float earthSelfAngle = 0.0f;    //地球自转角度
float moonAngle = 0.0f;

//光泽度
float shininess = 180.0f;


void display() {
    //第一部分：准备工作
    glEnable(GL_DEPTH_TEST);//开启深度测试,让球体有立体感

    glClearColor(0.0f, 0.0f, 0.1f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);//清除颜色缓冲和深度缓冲


    // 绘制背景（全屏纹理四边形）
    glPushMatrix();                     //保存当前模型视图矩阵
    glLoadIdentity();                   //重置为单位矩阵（忽略相机位置）
    glMatrixMode(GL_PROJECTION);        //切换到投影矩阵
    glPushMatrix();                     //保存当前投影矩阵
    glLoadIdentity();                   //重置投影矩阵
    gluOrtho2D(-1.0, 1.0, -1.0, 1.0); // 设置正交投影，范围 -1~1（屏幕坐标）

    // 关闭光照和深度测试（背景不受影响，且不遮挡3D物体）
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);

    // 绘制纹理四边形
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, bgTextureID);
    glColor3f(1.0f, 1.0f, 1.0f);      // 白色，保持纹理原色
    glBegin(GL_QUADS);
    glTexCoord2f(0.0f, 0.0f); glVertex2f(-1.0f, -1.0f); // 左下
    glTexCoord2f(1.0f, 0.0f); glVertex2f(1.0f, -1.0f); // 右下
    glTexCoord2f(1.0f, 1.0f); glVertex2f(1.0f, 1.0f); // 右上
    glTexCoord2f(0.0f, 1.0f); glVertex2f(-1.0f, 1.0f); // 左上
    glEnd();
    glDisable(GL_TEXTURE_2D);

    // 恢复深度测试和光照
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);

    // 恢复投影矩阵
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();


    //第二部分：摄像机
    glLoadIdentity();

    //摄像机位置，极坐标
    float camX = camRadius * sin(camAngle * 3.14159f / 180.0f) + panX;
    float camZ = camRadius * cos(camAngle * 3.14159f / 180.0f) + panZ;
    float camY = panY;
    //视线方向：在水平面上偏转 yawAngle
    float lookX = camX + sin(yawAngle * 3.14159f / 180.0f);//+号：视线逐渐靠近原点
    float lookZ = camZ - cos(yawAngle * 3.14159f / 180.0f);//-号：视线逐渐靠近原点

    gluLookAt(camX, 0.0f + camY, camZ,//位置向量,即观察者所处的位置
        lookX, 0.0f + camY, lookZ,//方向向量，即观察者的视线方向
        0.0f, 1.0f, 0.0f);//正视向量，不懂



    //第三部分；设置光源位置
    GLfloat lightPos[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);


    //第四部分：天体及轨道

    glColor3f(1.0f, 1.0f, 1.0f); // 白色
    glBegin(GL_LINE_LOOP);//等于画了一个360边形
    for (int i = 0; i < 360; i++) {
        float rad = i * 3.14159f / 180.0f;
        float x = 5.0f * cos(rad);
        float z = 5.0f * sin(rad);
        glVertex3f(x, 0.0f, z);
    }
    glEnd();

    //太阳
    glDisable(GL_LIGHTING);
    glColor3f(1.0f, 1.0f, 0.0f);//黄色
    drawTexturedSphere(sunSphere, 36, 18);
    glEnable(GL_LIGHTING);


    //地月系
    //地球
    glPushMatrix();//保存世界原点

    //地球公转
    glRotatef(earthAngle, 0.0f, 1.0f, 0.0f);//绕Y轴旋转
    glTranslatef(5.0f, 0.0f, 0.0f);//沿新坐标系X轴平移5个单位，轨道半径5.0

    //月亮
    glPushMatrix();
    //月球轨道
    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);//等于画了一个360边形
    for (int i = 0; i < 360; i++) {
        float rad = i * 3.14159f / 180.0f;
        float x = 0.5f * cos(rad);
        float z = 0.5f * sin(rad);
        glVertex3f(x, 0.0f, z);
    }
    glEnd();
    glRotatef(moonAngle, 0.0f, 1.0f, 0.0f);
    glTranslatef(0.5f, 0.0f, 0.0f);//轨道半径0.5
    glColor3f(0.33f, 0.33f, 0.33f);
    drawTexturedSphere(moonSphere, 16, 8);
    glPopMatrix();//把坐标原点切换回地球

    //地球自转
    glRotatef(earthSelfAngle, 0.0f, 1.0f, 0.0f);

    //放置地球
    glColor3f(0.2f, 0.4f, 1.0f);
    drawTexturedSphere(earthSphere, 24, 12);

    glPopMatrix();//把坐标原点切换回太阳

    glutSwapBuffers();//开启双缓冲
}




void update() {

    //视角连续移动
    //每帧只挪一点点，因为每秒刷新60帧，加起来就很丝滑
    //否则，每次按键只触发一次移动，会卡
    if (keyState['w'] || keyState['W']) panZ -= 0.02f;      //向前 
    if (keyState['s'] || keyState['S']) panZ += 0.02f;      //向后
    if (keyState['a'] || keyState['A']) panX -= 0.02f;      //向左
    if (keyState['d'] || keyState['D']) panX += 0.02f;      //向右
    if (keyState['q'] || keyState['Q']) yawAngle -= 0.5f;   //向左旋转视角
    if (keyState['e'] || keyState['E']) yawAngle += 0.5f;   //向右旋转视角
    if (specialKeyState[GLUT_KEY_UP]) panY += 0.02f;        //向上    
    if (specialKeyState[GLUT_KEY_DOWN]) panY -= 0.02f;      //向下

    //地球/月球公转动画
    earthAngle += 0.0833f;  //每秒要转360°/30=12°，12/144=0.0833
    moonAngle += 1.116f;      //月球公转周期27.3天，周期30*（27.3/365.25）=2.24秒，每秒要转360/2.24=160.7°，160.7/144=1.116                
    if (earthAngle > 360.0f) earthAngle -= 360.0f;
    if (moonAngle > 360.0f) moonAngle -= 360.0f;

    //地球自转动画
    earthSelfAngle += 2.0f;          // 每帧增加 2 度，看起来转得较快
    if (earthSelfAngle > 360.0f) earthSelfAngle -= 360.0f;

    glutPostRedisplay();//重绘窗口
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();  // 把投影表格清零，清空之前残留的数据
    gluPerspective(90.0, (double)w / (double)h, 0.1, 100.0); //视野角度、
    glMatrixMode(GL_MODELVIEW);
}


int main(int argc, char** argv) {

    std::cout << "欢迎使用太阳系模拟系统" << std::endl;
    std::cout << "=====================" << std::endl;
    std::cout << "以下是程序说明：" << std::endl << std::endl;
    std::cout << "1.模拟速度:"<<std::endl<<"每30秒模拟一年，屏幕刷新率为144HZ" << std::endl << std::endl;
    std::cout << "2.键位说明：" << std::endl << "W-向前，S-向后，A-向左，D-向右,Q-视角左转，E-视角右转,R—重置视角"<<std::endl;
    std::cout << "+-放大，--缩小，UP-向上，DOWN-向下" << std::endl;

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(2560, 1600);
    glutCreateWindow("太阳系");

    bgTextureID = loadTexture("assests/2k_stars_milky_way.jpg");

    //灯光
    glEnable(GL_LIGHTING);//启用光源功能
    glEnable(GL_LIGHT0);//设置第一个光源

    GLfloat lightPos[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);

    GLfloat lightColor[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_DIFFUSE, lightColor);//设置漫反射光颜色：迎着光的面
    glLightfv(GL_LIGHT0, GL_SPECULAR, lightColor);//设置高光颜色：反光点

    GLfloat ambientLight[] = { 0.1f, 0.1f, 0.1f, 1.0f };
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambientLight);//设置环境光颜色：背光面

    glEnable(GL_COLOR_MATERIAL);//颜色适配器

    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shininess);//生成高光斑点


    sunSphere = generateSphere(0.5f, 36, 18);
    earthSphere = generateSphere(0.1f, 24, 12);
    moonSphere = generateSphere(0.05f, 16, 8);

    //加载纹理
    sunSphere.textureID = loadTexture("assests/2k_sun.jpg");
    earthSphere.textureID = loadTexture("assests/2k_earth_daymap.jpg");
    moonSphere.textureID = loadTexture("assests/2k_moon.jpg");
    //将纹理的颜色与物体原有的颜色以及光照效果混合在一起
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

    //监听,注册
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutIdleFunc(update);
    glutKeyboardFunc(keyboardDown);
    glutKeyboardUpFunc(keyboardUp);
    glutSpecialFunc(specialKeysDown);
    glutSpecialUpFunc(specialKeysUp);

    // 进入 GLUT 事件循环（程序会一直运行）
    glutMainLoop();
    return 0;
}