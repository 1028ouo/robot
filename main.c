#include <stdio.h>
#include <math.h>
#include <GL/glu.h>
#include <GL/freeglut.h>

#define PI      3.141592653
#define Step    0.5

int     count=0;            // 走路的第幾拍
int     run_record=0;       // 有沒有在跑步
int     run_cnt=0;          // 跑步的第幾拍
float   jump_high=0;        // 跳多高
int     kneel_record=0;     // 記錄現在是蹲下還是站起來
int     acc=0;              // 記錄加速度
int     airbomb_record=0;   // 紀錄有沒有要發射炮彈
int     airbomb_pos=0;      // 紀錄發射到哪裡
int     grasp_record=0;     // 紀錄有沒有在抓東西
float   ball_pos=0, ball_record=0;

// 定義自身座標與角度
float   self_ang=-90.0, glob_ang=0.0;
float   rup_arm = 0, rdown_arm = 0;
float   lup_arm = 0, ldown_arm = 0;
float   rbig_leg = 0, rlil_leg = 0;
float   lbig_leg = 0, llil_leg = 0;
float   down_body=0;
float   obs_high=0, obs_num;
float   position[3]={8.0, 0.0, 0.0};
float   obs_pos[5][3]={{-5, 5, 7},{-8, 10, -5},{25, 15, 14},{16, 8, 23},{45, 18, 35}};

// 視角
float   eyeDx=0.0, eyeDy=0.0, eyeDz=0.0;
float   eyeAngx=0.0, eyeAngy=0.0, eyeAngz=0.0;
double  Eye[3]={0.0, 0.0, 30.0}, Focus[3]={0.0, 0.0, 0.0}, Vup[3]={0.0, 1.0, 0.0};
float   u[3][3]={{1.0,0.0,0.0}, {0.0,1.0,0.0}, {0.0,0.0,1.0}};
float   eye[3];
float   cv, sv; /* cos(5.0) and sin(5.0) */
float   zoom = 1.0f;  // 控制縮放比例
int style=0;
GLUquadricObj  *sphere=NULL, *cylind=NULL;
int width=512, height=512;

// 光源
/*----Define material properties for cube -----*/
float mat_ambient[] = {0.1, 0.3, 0.1, 1.0};
float mat_diffuse[] = {0.1, 0.9, 0.1, 1.0};
float mat_specular[] = {0.4, 0.4, 0.4, 1.0};
float mat_shininess = 64.0;
float flr_diffuse[] = {0.60, 0.60, 0.60, 1.0};
float flr_ambient[] = {0.3, 0.3, 0.3, 1.0};
float flr_specular[] = {0.0, 0.0, 0.0, 1.0};

/*----Define light source properties -------*/
float lit_position[] = {10.0, 40.0, 0.0, 1.0};
float lit_direction[] = {-1.0, -1.0, 1.0, 0.0};
float lit_diffuse[] = {0.8, 0.4, 0.4, 1.0};
float lit_specular[] = {0.7, 0.7, 0.7, 1.0};
float lit_emission[] = {0.8f, 0.4f, 0.4f, 0.4f};
float lit_cutoff = 30.0;
float lit_exponent = 10.0;
int record_lit = 1;

float lit1_position[] = {20, 25, 20, 0.0};
float lit1_diffuse[] = {1.0, 1.0, 1.0, 0.95};
float lit1_angle = 0.0;
float lit1_exponent = 90;                            // 聚光燈光束強度分佈
int record_lit1 = 1;

float lit2_position[] = {0.0f, 30.0f, 0.0f, 1.0f};      // 光源位置
float lit2_direction[] = {0.0f, -1.0f, 0.0f};           // 光束方向（單位向量）
float lit2_diffuse[] = {0.9f, 0.9f, 0.0f, 1.0f};        // 散射光顏色
float lit2_emission[] = {0.7f, 0.7f, 0.3f, 0.1f};       // 暖黃色發光效果
float lit2_specular[] = {0.7f, 0.7f, 0.0f, 1.0f};       // 鏡面反射顏色
float lit2_cutoff = 90.0f;                              // 聚光燈截止角度
float lit2_exponent = 5.0f;                            // 聚光燈光束強度分佈
float lit2_angle = 0.0;
int record_spotlight = 1;

float global_ambient[] = {0.2, 0.2, 0.2, 1.0};
int lightmode = 0;
float no_emission[] = {0.0f, 0.0f, 0.0f, 1.0f};    // 無發光（關閉發光）

// 材質
int select = 0;
unsigned int TextureID[4];
unsigned char circle[64][64][4];
unsigned char waterwave[64][64][4];
unsigned char star[64][64][4];
unsigned char land[64][64][4];
unsigned char brick[64][64][4];
float a[3], b[3];   /*---- the axes of billboard ----*/
float mtx[16]; /* the modelview matrix */

GLfloat fogColor[4] = { 0.5f, 0.5f, 0.5f, 1.0f }; // 灰色霧
GLfloat fogDensity = 0.05f;  // 霧的密度
GLenum fogMode = GL_EXP;
int recordfogmode=0;
float ds = 0.0, dt = 0.0;

// 精靈圖參數
GLuint spriteTexture;  // 精靈圖的紋理ID
int spriteRows = 4;    // 精靈圖的行數
int spriteCols = 4;    // 精靈圖的列數
int currentFrame = 0;  // 當前的動畫幀
float frameDuration = 100.0f; // 每幀持續時間（毫秒）

// 移動物體參數
float objectX = -1.0f; // 物體的X座標
float objectY = 0.0f;  // 物體的Y座標
float speed = 0.01f;   // 物體的移動速度


void set_fog() {       // 設置霧效
    // 啟用霧效
    glEnable(GL_FOG);

    // 設定霧的顏色
    glFogfv(GL_FOG_COLOR, fogColor);

    // 設定霧的模式
    glFogi(GL_FOG_MODE, fogMode);

    // 設定霧的透明度（密度）
    glFogf(GL_FOG_DENSITY, fogDensity);

    // 設定霧的範圍（如果是線性霧模式）
    glFogf(GL_FOG_START, 10.0f);
    glFogf(GL_FOG_END, 50.0f);
}
void changeFogMode(GLenum mode) {                   // 改變霧模式的函式
    fogMode = mode;
    glFogi(GL_FOG_MODE, fogMode);  // 更新霧模式
}
void changeFogDensity(float density) {              // 改變霧透明度的函式
    fogDensity = density;
    glFogf(GL_FOG_DENSITY, fogDensity);  // 更新霧的透明度（密度）
}

void loadSpriteTexture() {  // 加載精靈圖
    glGenTextures(1, &spriteTexture);
    glBindTexture(GL_TEXTURE_2D, spriteTexture);

    unsigned char textureData[4 * 4 * 3] = {
    255, 0, 0,   0, 255, 0,   0, 0, 255,   255, 255, 0,   // 第一行：紅、綠、藍、黃
    255, 255, 255, 128, 128, 128, 64, 64, 64,  0, 0, 0,    // 第二行：白、灰、深灰、黑
    255, 128, 0,  128, 0, 255, 0, 255, 128,  0, 128, 255,  // 第三行：橙、紫、粉、青
    255, 128, 128, 128, 255, 128, 128, 128, 255, 64, 128, 255 // 第四行：隨機顏色
};
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 4, 4, 0, GL_RGB, GL_UNSIGNED_BYTE, textureData);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
}
void drawSpriteFrame(float x, float y, float width, float height) {
    // 繪製精靈（Sprite）的一幀
    int row = currentFrame / spriteCols; // 計算當前幀的行
    int col = currentFrame % spriteCols; // 計算當前幀的列

    // 計算當前幀的紋理座標
    float uMin = col / (float)spriteCols;
    float uMax = (col + 1) / (float)spriteCols;
    float vMin = row / (float)spriteRows;
    float vMax = (row + 1) / (float)spriteRows;

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, spriteTexture);

    // 繪製精靈圖的當前幀
    glBegin(GL_QUADS);
    glTexCoord2f(uMin, vMax); glVertex2f(x, y);                // 左下
    glTexCoord2f(uMax, vMax); glVertex2f(x + width, y);        // 右下
    glTexCoord2f(uMax, vMin); glVertex2f(x + width, y + height); // 右上
    glTexCoord2f(uMin, vMin); glVertex2f(x, y + height);       // 左上
    glEnd();

    glDisable(GL_TEXTURE_2D);
}
void updateAnimation(int value) {   // 更新動畫
    // 更新幀索引
    currentFrame = (currentFrame + 1) % (spriteRows * spriteCols);

    // 更新物體位置（實現移動效果）
    objectX += speed;
    if (objectX > 1.0f) objectX = -1.0f; // 循環移動

    glutPostRedisplay();
    glutTimerFunc((int)frameDuration, updateAnimation, 0);
}

void draw_floor(){
    glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
    glBindTexture(GL_TEXTURE_2D, TextureID[0]);
    glMatrixMode(GL_TEXTURE);
    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
    for(int i=0;i<10;i++){
        for(int j=0;j<10;j++){
            // if((i+j)%2==0){
            //     glColor3f(0.6, 0.8, 0.2);
            // }
            // else{
            //     glColor3f(0.3, 0.4, 0.2);
            // }
            glBegin(GL_POLYGON);
                glTexCoord2f(0.0f, 0.0f); glVertex3f((i - 5.0) * 10.0, 0, (j - 5.0) * 10.0);
                glTexCoord2f(0.0f, 1.0f); glVertex3f((i - 5.0) * 10.0, 0, (j - 4.0) * 10.0);
                glTexCoord2f(1.0f, 1.0f); glVertex3f((i - 4.0) * 10.0, 0, (j - 4.0) * 10.0);
                glTexCoord2f(1.0f, 0.0f); glVertex3f((i - 4.0) * 10.0, 0, (j - 5.0) * 10.0);
            glEnd();
        }
    }
}
void draw_axes(){
    glDisable(GL_TEXTURE_2D);
    /*----繪製白色圓球-----*/
    glColor3f(0.9, 0.9, 0.9); // 設定顏色為接近白色
    gluSphere(sphere, 2.0, 12, 12); // 繪製半徑為2.0的圓球，12個切片和12個堆疊

    /*----繪製三個軸，顏色分別為品紅、青色和黃色--*/
    
    // 繪製 Z 軸
    glColor3f(0.0, 0.95, 0.95); // 設定顏色為青色
    gluCylinder(cylind, 0.5, 0.5, 10.0, 12, 3); // 繪製半徑為0.5，高度為10.0的圓柱，12邊近似圓，分為3部分

    // 繪製 Y 軸
    glPushMatrix(); // 保存當前矩陣狀態
    glRotatef(-90.0, 1.0, 0.0, 0.0); // 繞 X 軸旋轉90度
    glColor3f(0.95, 0.0, 0.95); // 設定顏色為品紅色
    gluCylinder(cylind, 0.5, 0.5, 10.0, 12, 3); // 繪製 Y 軸的圓柱
    glPopMatrix(); // 恢復矩陣狀態

    // 繪製 X 軸
    glColor3f(0.95, 0.95, 0.0); // 設定顏色為黃色
    glPushMatrix(); // 保存當前矩陣狀態
    glRotatef(90.0, 0.0, 1.0, 0.0); // 繞 Y 軸旋轉90度
    gluCylinder(cylind, 0.5, 0.5, 10.0, 12, 3); // 繪製 X 軸的圓柱
    glPopMatrix(); // 恢復矩陣狀態

    glPopMatrix(); // 恢復原始模型視圖矩陣
    glEnable(GL_TEXTURE_2D);
}

void draw_headAndtorso(){
    // 大頭
    glColor3f(1, 1, 1);
    glPushMatrix();
    glTranslatef(0, 16.5, 0.0); // 頭部在身體上方

    glTranslated(0, -9.75, 0);
    glRotatef(down_body, 0.0, 0.0, 1.0);      // 擺動幅度
    glTranslated(0, 9.75, 0);
    
    glScalef(1.0, 1.0, 1.1);
    gluSphere(sphere, 5.0, 20, 20);
    glPopMatrix();

    // 軀幹連頭的關節
    glColor3f(0.95, 0.95, 0.95);
    glPushMatrix(); // 保存當前變換矩陣
    glTranslatef(0.0, 12, 0.0);

    glTranslated(0, -5.25, 0);
    glRotatef(down_body, 0.0, 0.0, 1.0);      // 擺動幅度
    glTranslated(0, 5.25, 0);

    gluSphere(sphere, 3.0, 20, 20);
    glPopMatrix(); // 恢復之前的變換矩陣

    // 軀幹
    glColor3f(1.0, 1.0, 1.0);
    glPushMatrix();
    glTranslatef(0.0, 12, 0.0);

    glTranslated(0, -5.25, 0);
    glRotatef(down_body, 0.0, 0.0, 1.0);      // 擺動幅度
    glTranslated(0, 5.25, 0);

    glRotatef(90.0, 1.0, 0.0, 0.0);
    glRotatef(-90.0, 0.0, 0.0, 1.0);
    gluCylinder(cylind, 3, 3.5, 5.25, 12, 12);
    glPopMatrix();

    // 軀幹下體
    glColor3f(1,1,1);
    glPushMatrix(); // 保存當前變換矩陣
    glTranslatef(0.0, 6.75, 0.0);
    gluSphere(sphere, 3.5, 20, 20);
    glPopMatrix(); // 恢復之前的變換矩陣
}
void draw_arm(){
    // 前臂連身體的關節
    glColor3f(0.95, 0.95, 0.95);
    glPushMatrix(); // 保存當前變換矩陣
    glTranslatef(0, 12, 4);

    glTranslated(0, -5.25, 0);
    glRotatef(down_body, 0.0, 0.0, 1.0);      // 擺動幅度
    glTranslated(0, 5.25, 0);

    glutSolidSphere(1.0, 20, 20);  // 繪製球體
    glPopMatrix(); // 恢復之前的變換矩陣

    // 前臂
    glColor3f(1.0, 1.0, 1.0);
    glPushMatrix();
    glTranslatef(0, 12, 4);

    glTranslated(0, -5.25, 0);
    glRotatef(down_body, 0.0, 0.0, 1.0);      // 擺動幅度
    glTranslated(0, 5.25, 0);

    glRotatef(90.0, 1.0, 0.0, 0.0);
    glRotatef(-90.0, 0.0, 0.0, 1.0);
    glRotatef(lup_arm, 1.0, 0.0, 0);      // 擺動幅度
    gluCylinder(cylind, 1.0, 1.2, 3.0, 12, 12);
    glPopMatrix();

    // 前臂連下臂的關節
    glColor3f(0,0,0);
    glPushMatrix(); // 保存當前變換矩陣
    glTranslatef(0, 9, 4);

    glTranslated(0, -2.25, 0);
    glRotatef(down_body, 0.0, 0.0, 1.0);      // 擺動幅度
    glTranslated(0, 2.25, 0);

    glTranslated(0, 3, 4);
    glRotatef(-lup_arm, 0.0, 0.0, 1.0);      // 擺動幅度
    glTranslated(0,-3, -4);

    glutSolidSphere(1.1, 20, 20);  // 繪製球體
    glPopMatrix(); // 恢復之前的變換矩陣

    // 下臂
    glColor3f(0.5, 0.5, 0.5);
    glPushMatrix();
    glTranslatef(0, 9, 4);

    glTranslated(0, -2.25, 0);
    glRotatef(down_body, 0.0, 0.0, 1.0);      // 擺動幅度
    glTranslated(0, 2.25, 0);

    glTranslated(0, 3, 4);
    glRotatef(-lup_arm, 0.0, 0.0, 1.0);      // 擺動幅度
    glTranslated(0,-3, -4);

    glRotatef(-ldown_arm, 0.0, 0.0, 1.0);      // 擺動幅度
    glRotatef(90.0, 1.0, 0.0, 0.0);
    glRotatef(-90.0, 0.0, 0.0, 1.0);
    gluCylinder(cylind, 1.2, 1.3, 3.0, 12, 12);
    glPopMatrix();

    ////////////////////////////////////////////////////
    // 右臂
    // 前臂連身體的關節
    glColor3f(0.95, 0.95, 0.95);
    glPushMatrix(); // 保存當前變換矩陣
    glTranslatef(0, 12, -4);

    glTranslated(0, -5.25, 0);
    glRotatef(down_body, 0.0, 0.0, 1.0);      // 擺動幅度
    glTranslated(0, 5.25, 0);

    glutSolidSphere(1.0, 20, 20);  // 繪製球體
    glPopMatrix(); // 恢復之前的變換矩陣

    // 前臂
    glColor3f(1.0, 1.0, 1.0);
    glPushMatrix();
    glTranslatef(0, 12, -4);

    glTranslated(0, -5.25, 0);
    glRotatef(down_body, 0.0, 0.0, 1.0);      // 擺動幅度
    glTranslated(0, 5.25, 0);

    glRotatef(90.0, 1.0, 0.0, 0.0);
    glRotatef(-90.0, 0.0, 0.0, 1.0);
    glRotatef(rup_arm, 1.0, 0.0, 0);      // 擺動幅度
    gluCylinder(cylind, 1.0, 1.2, 3.0, 12, 12);
    glPopMatrix();
    
    // 前臂連下臂的關節
    glColor3f(0,0,0);
    glPushMatrix(); // 保存當前變換矩陣
    glTranslatef(0, 9, -4);

    glTranslated(0, -2.25, 0);
    glRotatef(down_body, 0.0, 0.0, 1.0);      // 擺動幅度
    glTranslated(0, 2.25, 0);

    glTranslated(0, 3, -4);
    glRotatef(-rup_arm, 0.0, 0.0, 1.0);      // 擺動幅度
    glTranslated(0,-3, 4);

    glutSolidSphere(1.1, 20, 20);  // 繪製球體
    glPopMatrix(); // 恢復之前的變換矩陣

    // 下臂
    glColor3f(0.7, 0.7, 0.7);
    glPushMatrix();
    glTranslatef(0, 9, -4);

    glTranslated(0, -2.25, 0);
    glRotatef(down_body, 0.0, 0.0, 1.0);      // 擺動幅度
    glTranslated(0, 2.25, 0);

    glTranslated(0, 3,-4);
    glRotatef(-rup_arm, 0.0, 0.0, 1.0);      // 擺動幅度
    glTranslated(0,-3,4);

    glRotatef(-rdown_arm, 0.0, 0.0, 1.0);      // 擺動幅度
    glRotatef(90.0, 1.0, 0.0, 0.0);
    glRotatef(-90.0, 0.0, 0.0, 1.0);
    gluCylinder(cylind, 1.2, 1.3, 3.0, 12, 12);
    glPopMatrix();
}
void draw_leg(){
    // 大腿連下體的關節
    glColor3f(0.95, 0.95, 0.95);
    glPushMatrix(); // 保存當前變換矩陣
    glTranslatef(0, 3.75, 1);
    glutSolidSphere(0.75, 20, 20);  // 繪製球體
    glPopMatrix(); // 恢復之前的變換矩陣

    // 大腿
    glColor3f(1.0, 1.0, 1.0);
    glPushMatrix();
    glTranslatef(0, 3.75, 1);
    glRotatef(90.0, 1.0, 0.0, 0.0);
    glRotatef(-90.0, 0.0, 0.0, 1.0);
    glRotatef(lbig_leg, 1.0, 0.0, 0);      // 擺動幅度
    gluCylinder(cylind, 0.75, 0.75, 1.75, 12, 12);
    glPopMatrix();

    // 大腿連小腿的關節
    glColor3f(0.95, 0.95, 0.95);
    glPushMatrix(); // 保存當前變換矩陣
    glTranslatef(0, 2, 1);

    glTranslated(0, 1.75, -1);
    glRotatef(-lbig_leg, 0.0, 0.0, 1.0);      // 擺動幅度
    glTranslated(0, -1.75, 1);

    glutSolidSphere(0.75, 20, 20);  // 繪製球體
    glPopMatrix(); // 恢復之前的變換矩陣

    // 小腿
    glColor3f(0.5, 0.5, 0.5);
    glPushMatrix();
    glTranslatef(0, 2, 1);

    glTranslated(0, 1.75, -1);
    glRotatef(-lbig_leg, 0.0, 0.0, 1.0);      // 擺動幅度
    glTranslated(0, -1.75, 1);

    glRotatef(-llil_leg, 0.0, 0.0, 1.0);      // 擺動幅度
    glRotatef(90.0, 1.0, 0.0, 0.0);
    glRotatef(-90.0, 0.0, 0.0, 1.0);
    gluCylinder(cylind, 0.75, 0.75, 2, 12, 12);
    glPopMatrix();

    ////////////////////////////////////////////////////
    // 右腿
    // 大腿連下體的關節
    glColor3f(0.95, 0.95, 0.95);
    glPushMatrix(); // 保存當前變換矩陣
    glTranslatef(0, 3.75, -1);
    glutSolidSphere(0.75, 20, 20);  // 繪製球體
    glPopMatrix(); // 恢復之前的變換矩陣

    // 大腿
    glColor3f(1.0, 1.0, 1.0);
    glPushMatrix();
    glTranslatef(0, 3.75, -1);
    glRotatef(90.0, 1.0, 0.0, 0.0);
    glRotatef(-90.0, 0.0, 0.0, 1.0);
    glRotatef(rbig_leg, 1.0, 0.0, 0);      // 擺動幅度
    gluCylinder(cylind, 0.75, 0.75, 1.75, 12, 12);
    glPopMatrix();

    // 大腿連小腿的關節
    glColor3f(0.95, 0.95, 0.95);
    glPushMatrix(); // 保存當前變換矩陣
    glTranslatef(0, 2, -1);

    glTranslated(0, 1.75, 1);
    glRotatef(-rbig_leg, 0.0, 0.0, 1.0);      // 擺動幅度
    glTranslated(0, -1.75, -1);

    glutSolidSphere(0.75, 20, 20);  // 繪製球體
    glPopMatrix(); // 恢復之前的變換矩陣

    // 小腿
    glColor3f(0.7,0.7,0.7);
    glPushMatrix();
    glTranslatef(0, 2, -1);

    glTranslated(0, 1.75, 1);
    glRotatef(-rbig_leg, 0.0, 0.0, 1.0);      // 擺動幅度
    glTranslated(0, -1.75, -1);

    glRotatef(90.0, 1.0, 0.0, 0.0);
    glRotatef(-90.0, 0.0, 0.0, 1.0);
    glRotatef(rlil_leg, 1.0, 0.0, 0);      // 擺動幅度
    gluCylinder(cylind, 0.75, 0.75, 2, 12, 12);
    glPopMatrix();

    // // 腳
    // glColor3f(1.0, 1.0, 1.0);
    // glPushMatrix();
    // glTranslatef(1.25, 1.0, -1);
    // glRotatef(90.0, 1.0, 0.0, 0.0);
    // glRotatef(-90.0, 0.0, 0.0, 1.0);
    // gluCylinder(cylind, 1, 1.2, 1.0, 12, 12);
    // glPopMatrix();
}

void draw_obstacle(){
    // 障礙物
    glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glBindTexture(GL_TEXTURE_2D, TextureID[1]);
    glMatrixMode(GL_TEXTURE);
    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);

    glColor3f(1.0, 0.6, 0.1);
    
    for(int i=0; i<5;i++){
        glPushMatrix();
        if(i==obs_num){
            glTranslatef(obs_pos[i][0], obs_pos[i][1]+obs_high, obs_pos[i][2]);
        }
        else{
            glTranslatef(obs_pos[i][0], obs_pos[i][1], obs_pos[i][2]);
        }
        glRotatef(90.0, 1.0, 0.0, 0.0);
        glRotatef(-90.0, 0.0, 0.0, 1.0);
        gluCylinder(cylind, 0, 2, obs_pos[i][1], 12, 12);
        glPopMatrix();
    }
}
void draw_airbomb(){
    glColor3f(1.0, 1.0, 0.0);
    glPushMatrix(); // 保存當前變換矩陣
    glTranslatef(7 + airbomb_pos*0.05, 12, 4);
    glutSolidSphere(1.0, 20, 20);  // 繪製球體
    glPopMatrix(); // 恢復之前的變換矩陣
}
void draw_ball(){
    glColor3f(1.0, 0.65, 0.0);
    glPushMatrix(); // 保存當前變換矩陣
    glTranslatef(3, 6 + ball_pos * 0.05, 4);
    glutSolidSphere(1.0, 20, 20);  // 繪製球體
    glPopMatrix(); // 恢復之前的變換矩陣
}
void draw_lightball(){
    // glPushMatrix();                            // 儲存當前模型視圖矩陣
    //     glLoadIdentity();                      // 將矩陣重置為單位矩陣
    //     glLightfv(GL_LIGHT1, GL_POSITION, lit1_position); // 設定光源1在眼座標系中的位置

    //     glTranslatef(lit1_position[0], lit1_position[1], lit1_position[2]); // 將座標系移動到光源的位置
    //     glDisable(GL_LIGHTING);                // 暫時停用光照系統以便渲染光源模型
    //     glDisable(GL_CULL_FACE);               // 停用面消隱以確保球體完整渲染
    //     glColor3f(0.80, 0.80, 0.0);            // 設定光源模型的顏色為黃色
    //     glutSolidSphere(0.1, 12, 12);          // 繪製光源模型為半徑0.3的實心球
    // glPopMatrix();                             // 恢復之前儲存的矩陣
    // glEnable(GL_CULL_FACE);                    // 重新啟用面消隱

    glPushMatrix();                            // 儲存當前模型視圖矩陣
        // glRotatef(lit1_angle, 0.0, 1.0, 0.0);   // 繞 y 軸旋轉光源位置

        glMaterialfv(GL_FRONT, GL_EMISSION, lit_emission); // 啟用發光效果
        glPushMatrix();                        // 儲存當前模型視圖矩陣
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);  // 設定混合模式
            glTranslatef(lit_position[0], lit_position[1], lit_position[2]); // 將座標系移動到光源位置
            glColor3f(1.0, 0.0, 0.0);          // 設定光源模型的顏色為紅色
            glutWireSphere(0.5, 8, 8);         // 繪製光源模型為半徑0.5的線框球
            // 渲染光暈（用多層圓形模擬不同透明度的光暈）
            glColor4f(1.0f, 0.0f, 0.0f, 0.4f);  // 設定紅色光暈的顏色和透明度
            glutSolidSphere(1.5f, 50, 50);  // 渲染一個比光源大的球體（模擬光暈）

            glColor4f(1.0f, 0.0f, 0.0f, 0.2f);  // 較低透明度的光暈層
            glutSolidSphere(2.5f, 50, 50);  // 渲染另一層較大的球體

            glColor4f(1.0f, 0.0f, 0.0f, 0.1f);  // 更低透明度的光暈層
            glutSolidSphere(3.5f, 50, 50);  // 渲染更大的球體來模擬光暈外圍的擴散
            glDisable(GL_BLEND);
        glPopMatrix();                         // 恢復之前儲存的矩陣
        glMaterialfv(GL_FRONT, GL_EMISSION, no_emission); // 啟用發光效果

        glEnable(GL_LIGHTING);                 // 重新啟用光照系統
        glLightfv(GL_LIGHT0, GL_POSITION, lit_position); // 更新光源0的位置
        glLightfv(GL_LIGHT0, GL_SPOT_DIRECTION, lit_direction); // 更新光源0的聚光方向
    glPopMatrix();                             // 恢復之前儲存的矩陣

    glPushMatrix();                            // 儲存當前模型視圖矩陣
        glRotatef(lit1_angle, 0.0, 1.0, 0.0);   // 繞 y 軸旋轉光源位置

        glPushMatrix();                        // 儲存當前模型視圖矩陣
            glTranslatef(lit1_position[0], lit1_position[1], lit1_position[2]); // 將座標系移動到光源位置
            glColor3f(0.80, 0.80, 0.0); 
            glutWireSphere(0.8, 8, 8);
        glPopMatrix();                         // 恢復之前儲存的矩陣s

        glEnable(GL_LIGHTING);                 // 重新啟用光照系統
        glLightfv(GL_LIGHT1, GL_POSITION, lit1_position);
    glPopMatrix();                             // 恢復之前儲存的矩陣
}
void draw_spotlight(){

    glPushMatrix();                            // 儲存當前模型視圖矩陣
        glRotatef(lit2_angle, 0.0, 1.0, 0.0);   // 繞 y 軸旋轉光源位置

        glMaterialfv(GL_FRONT, GL_EMISSION, lit2_emission); // 啟用發光效果
        glPushMatrix();                        // 儲存當前模型視圖矩陣
            // 啟用混合模式（用於透明度）
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);  // 設定混合模式
            glTranslatef(lit2_position[0], lit2_position[1], lit2_position[2]); // 將座標系移動到光源位置
            glDisable(GL_LIGHTING);                // 暫時停用光照系統以便渲染光源模型
            glDisable(GL_CULL_FACE);               // 停用面消隱以確保球體完整渲染
            glColor3f(0.4, 0.4, 0.0);
            glutSolidSphere(1.0, 8, 8);
            // 渲染光暈（用多層圓形模擬不同透明度的光暈）
            glColor4f(1.0f, 1.0f, 0.0f, 0.4f);  // 設定黃色光暈的顏色和透明度
            glutSolidSphere(1.5f, 50, 50);  // 渲染一個比光源大的球體（模擬光暈）

            glColor4f(1.0f, 1.0f, 0.0f, 0.2f);  // 較低透明度的光暈層
            glutSolidSphere(2.5f, 50, 50);  // 渲染另一層較大的球體

            glColor4f(1.0f, 1.0f, 0.0f, 0.1f);  // 更低透明度的光暈層
            glutSolidSphere(3.5f, 50, 50);  // 渲染更大的球體來模擬光暈外圍的擴散
            glDisable(GL_BLEND);
        glPopMatrix();                         // 恢復之前儲存的矩陣
        glMaterialfv(GL_FRONT, GL_EMISSION, no_emission);

        glEnable(GL_LIGHTING);                 // 重新啟用光照系統
        glLightfv(GL_LIGHT2, GL_POSITION, lit2_position); // 更新光源2的位置

        float target_x = position[0] - sin(self_ang* M_PI / 180.0f) * 5.0f;
        float target_y = position[1] - 0.5f; // 向下稍微偏移
        float target_z = position[2] - cos(self_ang * M_PI / 180.0f) * 5.0f;

        // 計算方向向量（target - position）
        float direction_x = target_x - lit2_position[0];
        float direction_y = target_y - lit2_position[1];
        float direction_z = target_z - lit2_position[2];

        // 單位化方向向量
        float magnitude = sqrt(direction_x * direction_x + direction_y * direction_y + direction_z * direction_z);
        direction_x /= magnitude;
        direction_y /= magnitude;
        direction_z /= magnitude;

        float spotlight_direction[] = {direction_x, direction_y, direction_z};

        glLightfv(GL_LIGHT2, GL_SPOT_DIRECTION, spotlight_direction); // 更新光源2的聚光方向
    glPopMatrix();                             // 恢復之前儲存的矩陣
}

void walk(){
    count++;
    int step=count%4;
    if(step==0 || step==2){         // 變成原樣
        rup_arm=0;
        rdown_arm=0;
        llil_leg=0;
        lbig_leg=0;

        lup_arm=0;
        ldown_arm=0;
        rlil_leg=0;
        rbig_leg=0;
    }
    else if(step==1){               // 左腿往前
        // 右前臂左腿向前
        rup_arm-=10;
        rdown_arm-=20;
        llil_leg+=20;
        lbig_leg+=10;

        // 左臂右腿往後        
        lup_arm+=10;
        rlil_leg+=10;
        rbig_leg-=20;
    }
    else if(step==3){               // 右腿往前
        // 左前臂右腿向前
        lup_arm-=10;
        ldown_arm-=20;
        rlil_leg+=20;
        rbig_leg+=10;

        // 右臂左腿往後        
        rup_arm+=10;
        llil_leg+=10;
        lbig_leg-=20;
    }
}
void run(){
    run_cnt++;
    int step=run_cnt%4;
    ldown_arm=-90;
    rdown_arm=-90;
    if(step==0 || step==2){         // 變成原樣
        lup_arm=0;
        rup_arm=0;

        rlil_leg=0;
        rbig_leg=0;
        llil_leg=0;
        lbig_leg=0;
    }
    else if(step==1){               // 左腿往前
        // 右前臂向前，左前臂向後
        rup_arm+=30;
        lup_arm-=30;

        // 左腿向前，右腿往後        
        llil_leg+=40;
        lbig_leg+=50;

        rlil_leg+=20;
        rbig_leg-=40;
    }
    else if(step==3){               // 右腿往前
        // 左前臂向前，右前臂向後
        rup_arm-=30;
        lup_arm+=30;

        // 右腿往前，左腿向後
        rlil_leg+=40;
        rbig_leg+=50;

        llil_leg+=20;
        lbig_leg-=40;
    }
}

void Create_Texture_Circle() {
    int y, x, i, temp;

    // 初始化背景為淺灰色（白色系）
    for (y = 0; y < 64; y++) {
        for (x = 0; x < 64; x++) {
            circle[y][x][0] = 230;  // 紅色分量
            circle[y][x][1] = 230;  // 綠色分量
            circle[y][x][2] = 230;  // 藍色分量
            circle[y][x][3] = 255;  // 不透明
        }
    }

    // 第一部分：繪製左右邊緣為稍深灰色
    for (y = 16, x = 0; y < 48; y++) {
        if (y <= 20 && y >= 17)
            x = x + 2;
        else if (y == 22 || y == 25 || y == 31)
            x = x + 1;
        else if (y == 42 || y == 39 || y == 33)
            x = x - 1;
        else if (y <= 47 && y >= 44)
            x = x - 2;

        temp = x;
        for (x = 0; x < temp; x++) {
            circle[y][x][0] = 210;  // 深灰
            circle[y][x][1] = 210;
            circle[y][x][2] = 210;
            circle[y][x][3] = 255;  // 不透明
        }
        for (x = 64 - temp; x < 64; x++) {
            circle[y][x][0] = 210;
            circle[y][x][1] = 210;
            circle[y][x][2] = 210;
            circle[y][x][3] = 255;
        }
        x = temp;
    }

    // 第二部分：繪製上下邊緣為稍深灰色
    for (x = 16, y = 0; x < 48; x++) {
        if (x <= 20 && x >= 17)
            y = y + 2;
        else if (x == 22 || x == 25 || x == 31)
            y = y + 1;
        else if (x == 42 || x == 39 || x == 33)
            y = y - 1;
        else if (x <= 47 && x >= 44)
            y = y - 2;

        temp = y;
        for (y = 0; y < temp; y++) {
            circle[y][x][0] = 210;  // 深灰
            circle[y][x][1] = 210;
            circle[y][x][2] = 210;
            circle[y][x][3] = 255;
        }
        for (y = 64 - temp; y < 64; y++) {
            circle[y][x][0] = 210;
            circle[y][x][1] = 210;
            circle[y][x][2] = 210;
            circle[y][x][3] = 255;
        }
        y = temp;
    }

    // 第三部分：繪製左上角的白色方塊
    for (i = 0; i < 61; i++) {
        for (y = i; y < 4 + i; y++) {
            for (x = i; x < 4 + i; x++) {
                circle[y][x][0] = 255;  // 純白
                circle[y][x][1] = 255;
                circle[y][x][2] = 255;
                circle[y][x][3] = 255;
            }
        }
    }

    // 第四部分：繪製右上角的白色方塊
    for (i = 0; i < 61; i++) {
        for (y = i; y < 4 + i; y++) {
            for (x = 60 - i; x < 64 - i; x++) {
                circle[y][x][0] = 255;  // 純白
                circle[y][x][1] = 255;
                circle[y][x][2] = 255;
                circle[y][x][3] = 255;
            }
        }
    }
}
void brick_pattern() {
    int y, x, i;

    for (y = 0; y < 12; y++) { /*----Create the first row of bricks----*/
        for (x = 0; x < 2; x++) {
            brick[y][x][0] = 140;
            brick[y][x][1] = 140;
            brick[y][x][2] = 140;
            brick[y][x][3] = 255;
        }

        for (x = 2; x < 30; x++) {
            brick[y][x][0] = 200;
            brick[y][x][1] = 0;
            brick[y][x][2] = 0;
            brick[y][x][3] = 255;
        }

        for (x = 30; x < 34; x++) {
            brick[y][x][0] = 140;
            brick[y][x][1] = 140;
            brick[y][x][2] = 140;
            brick[y][x][3] = 255;
        }

        for (x = 34; x < 62; x++) {
            brick[y][x][0] = 200;
            brick[y][x][1] = 0;
            brick[y][x][2] = 0;
            brick[y][x][3] = 255;
        }

        for (x = 62; x < 64; x++) {
            brick[y][x][0] = 140;
            brick[y][x][1] = 140;
            brick[y][x][2] = 140;
            brick[y][x][3] = 255;
        }
    }

    for (y = 12; y < 16; y++) /*--Create the cement between two breick layers */
        for (x = 0; x < 64; x++) {
            brick[y][x][0] = 140;
            brick[y][x][1] = 140;
            brick[y][x][2] = 140;
            brick[y][x][3] = 255;
        }

    for (y = 16; y < 28; y++) { /*--Create the 2nd layer of bricks---*/
        for (x = 0; x < 14; x++) {
            brick[y][x][0] = 200;
            brick[y][x][1] = 0;
            brick[y][x][2] = 0;
            brick[y][x][3] = 255;
        }

        for (x = 14; x < 18; x++) {
            brick[y][x][0] = 140;
            brick[y][x][1] = 140;
            brick[y][x][2] = 140;
            brick[y][x][3] = 255;
        }

        for (x = 18; x < 46; x++) {
            brick[y][x][0] = 200;
            brick[y][x][1] = 0;
            brick[y][x][2] = 0;
            brick[y][x][3] = 255;
        }

        for (x = 46; x < 50; x++) {
            brick[y][x][0] = 140;
            brick[y][x][1] = 140;
            brick[y][x][2] = 140;
            brick[y][x][3] = 255;
        }

        for (x = 50; x < 64; x++) {
            brick[y][x][0] = 200;
            brick[y][x][1] = 0;
            brick[y][x][2] = 0;
            brick[y][x][3] = 255;
        }
    }

    for (y = 28; y < 32; y++) /*---Add another layer of cement----*/
        for (x = 0; x < 64; x++) {
            brick[y][x][0] = 140;
            brick[y][x][1] = 140;
            brick[y][x][2] = 140;
            brick[y][x][3] = 255;
        }

    for (y = 32; y < 64; y++)
        for (x = 0; x < 64; x++)
            for (i = 0; i < 4; i++)
                brick[y][x][i] = brick[y - 32][x][i];
}
void Create_Texture_Land() {
    int x, y, i;

    for (y = 0; y < 32; y++)
        for (x = 0; x < 32; x++) {
            land[x][y][0] = 240;
            land[x][y][1] = 240;
            land[x][y][2] = 240;
            land[x][y][3] = 255;
        }

    for (x = 24; x < 32; x++) {
        land[x][0][0] = 255;
        land[x][0][1] = 200;
        land[x][0][2] = 200;
        land[x][0][3] = 255;

        land[0][x][0] = 255;
        land[0][x][1] = 200;
        land[0][x][2] = 200;
        land[0][x][3] = 255;
    }
    for (x = 26; x < 32; x++) {
        land[x][1][0] = 255;
        land[x][1][1] = 200;
        land[x][1][2] = 200;
        land[x][1][3] = 255;

        land[1][x][0] = 255;
        land[1][x][1] = 200;
        land[1][x][2] = 200;
        land[1][x][3] = 255;
    }
    for (x = 27; x < 32; x++) {
        for (y = 2; y < 4; y++) {
            land[x][y][0] = 255;
            land[x][y][1] = 200;
            land[x][y][2] = 200;
            land[x][y][3] = 255;

            land[y][x][0] = 255;
            land[y][x][1] = 200;
            land[y][x][2] = 200;
            land[y][x][3] = 255;
        }
    }
    for (x = 28; x < 32; x++) {
        for (y = 4; y < 7; y++) {
            land[x][y][0] = 255;
            land[x][y][1] = 200;
            land[x][y][2] = 200;
            land[x][y][3] = 255;

            land[y][x][0] = 255;
            land[y][x][1] = 200;
            land[y][x][2] = 200;
            land[y][x][3] = 255;
        }
    }
    for (x = 29; x < 32; x++) {
        for (y = 7; y < 9; y++) {
            land[x][y][0] = 255;
            land[x][y][1] = 200;
            land[x][y][2] = 200;
            land[x][y][3] = 255;

            land[y][x][0] = 255;
            land[y][x][1] = 200;
            land[y][x][2] = 200;
            land[y][x][3] = 255;
        }
    }
    for (x = 30; x < 32; x++) {
        for (y = 9; y < 12; y++) {
            land[x][y][0] = 255;
            land[x][y][1] = 200;
            land[x][y][2] = 200;
            land[x][y][3] = 255;

            land[y][x][0] = 255;
            land[y][x][1] = 200;
            land[y][x][2] = 200;
            land[y][x][3] = 255;
        }
    }
    for (x = 31; x < 32; x++) {
        for (y = 12; y < 16; y++) {
            land[x][y][0] = 255;
            land[x][y][1] = 200;
            land[x][y][2] = 200;
            land[x][y][3] = 255;

            land[y][x][0] = 255;
            land[y][x][1] = 200;
            land[y][x][2] = 200;
            land[y][x][3] = 255;
        }
    }

    for (y = 16; y < 32; y++)
        for (x = 16; x < 32; x++) {
            land[x][y][0] = 200;
            land[x][y][1] = 160;
            land[x][y][2] = 255;
            land[x][y][3] = 255;
        }
    for (y = 20; y < 32; y++)
        for (x = 20; x < 32; x++) {
            land[x][y][0] = 255;
            land[x][y][1] = 200;
            land[x][y][2] = 255;
            land[x][y][3] = 255;
        }

    for (x = 63; x > 31; x--) {
        for (y = 0; y < 32; y++)
            for (i = 0; i < 4; i++)
                land[x][y][i] = land[63 - x][y][i];
    }

    /* Create the rest half part */
    for (y = 32; y < 64; y++)
        for (x = 0; x < 64; x++)
            for (i = 0; i < 4; i++)
                land[x][y][i] = land[x][63 - y][i];
}
void Create_Texture_Star() {
    int x, y, i;

    for (x = 0; x < 64; x++)
        for (y = 0; y < 64; y++) {
            star[x][y][0] = 255;
            star[x][y][1] = 255;
            star[x][y][2] = 255;
            star[x][y][3] = 255;
        }

    x = 31;
    y = 60;
    while (x >= 12) {
        for (i = y; i > 4; i--) {
            star[x][i][0] = 100;
            star[x][i][1] = 100;
            star[x][i][2] = 255;
            star[x][i][3] = 255;
        }
        y -= 3;
        x--;
    }
    x = 31;
    y = 20;
    while (x >= 12) {
        for (i = y; i > 4; i--) {
            star[x][i][0] = 255;
            star[x][i][1] = 255;
            star[x][i][2] = 255;
            star[x][i][3] = 255;
        }
        y -= 1;
        x--;
    }
    x = 4;
    y = 40;
    while (y >= 18) {
        for (i = x; i < 32; i++) {
            star[i][y][0] = 100;
            star[i][y][1] = 100;
            star[i][y][2] = 255;
            star[i][y][3] = 255;
        }
        y -= 1;
        if ((y % 2) == 1)
            x += 2;
        else
            x++;
    }

    for (x = 63; x > 31; x--)
        for (y = 0; y < 64; y++)
            for (i = 0; i < 4; i++)
                star[x][y][i] = star[63 - x][y][i];
}
void compute_ab_axes(void) {
    float w0, w2;
    double len;

    /*----Get w0 and w2 from the modelview matrix mtx[] ---*/
    w0 = mtx[2];
    w2 = mtx[10];

    len = sqrt(w0 * w0 + w2 * w2);
    /*---- Define the a and b axes for billboards ----*/
    b[0] = 0.0;
    b[1] = 1.0;
    b[2] = 0.0;
    a[0] = w2 / len;
    a[1] = 0.0;
    a[2] = -w0 / len;
}
void draw_billboard(float x, float z, float w, float h) {
    float v0[3], v1[3], v2[3], v3[3];

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glEnable(GL_ALPHA_TEST);
    glAlphaFunc(GL_GREATER, 0.5);
    glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

    /*----Compute the 4 vertices of the billboard ----*/
    v0[0] = x - (w / 2) * a[0];
    v0[1] = 0.0;
    v0[2] = z - (w / 2) * a[2];
    v1[0] = x + (w / 2) * a[0];
    v1[1] = 0.0;
    v1[2] = z + (w / 2) * a[2];
    v2[0] = x + (w / 2) * a[0];
    v2[1] = h;
    v2[2] = z + (w / 2) * a[2];
    v3[0] = x - (w / 2) * a[0];
    v3[1] = h;
    v3[2] = z - (w / 2) * a[2];

    glBegin(GL_QUADS);
    glTexCoord2f(0.0, 0.0);
    glVertex3fv(v0);
    glTexCoord2f(1.0, 0.0);
    glVertex3fv(v1);
    glTexCoord2f(1.0, 1.0);
    glVertex3fv(v2);
    glTexCoord2f(0.0, 1.0);
    glVertex3fv(v3);
    glEnd();
    glDisable(GL_ALPHA_TEST);
    glDisable(GL_BLEND);
}

void set_light(){
    glShadeModel(GL_SMOOTH); // 設定光照模式為平滑著色，讓光影效果更自然
    glEnable(GL_LIGHTING);   // 啟用光照系統，使場景能受光源影響

    // 設定光源0的屬性
    glEnable(GL_LIGHT0);
    // glLightf(GL_LIGHT0, GL_SPOT_CUTOFF, lit_cutoff);        // 設定光源0的聚光角度
    glLightfv(GL_LIGHT0, GL_DIFFUSE, lit_diffuse);          // 設定光源0的散射光顏色
    glLightfv(GL_LIGHT0, GL_SPECULAR, lit_specular);        // 設定光源0的鏡面反射顏色
    glLightf(GL_LIGHT0, GL_SPOT_EXPONENT, lit_exponent);    // 設定光源0的聚光指數，影響光束集中程度

    // 設定光源1的屬性
    glEnable(GL_LIGHT1);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, lit1_diffuse);         // 設定光源1的散射光顏色
    // glLightfv(GL_LIGHT1, GL_SPECULAR, lit_specular);        // 設定光源1的鏡面反射顏色

    // 設定光源2
    glEnable(GL_LIGHT2);
    glLightf(GL_LIGHT2, GL_SPOT_CUTOFF, lit2_cutoff);
    glLightfv(GL_LIGHT2, GL_DIFFUSE, lit2_diffuse);
    glLightfv(GL_LIGHT2, GL_SPECULAR, lit2_specular);
    glLightf(GL_LIGHT2, GL_SPOT_EXPONENT, lit2_exponent);

    // 設定全域光照屬性
    glLightModeli(GL_LIGHT_MODEL_LOCAL_VIEWER, GL_TRUE);    // 啟用局部觀察者模式，光照計算更精確
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, global_ambient); // 設定全域環境光的顏色

    // 啟用背面消隱，避免渲染背向攝影機的面
    glCullFace(GL_BACK);      // 指定消隱背面
    glEnable(GL_CULL_FACE);   // 啟用面消隱
}
void set_texture(){
    // 啟用 2D 紋理映射功能
    glEnable(GL_TEXTURE_2D);

    // 生成 4 個紋理對應的 ID 並儲存到 TextureID 陣列中
    glGenTextures(4, TextureID);

    // 建立圓形的紋理
    Create_Texture_Circle();
    // 設定紋理數據的對齊方式為 4 字節對齊
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    // 綁定第一個紋理 ID
    glBindTexture(GL_TEXTURE_2D, TextureID[0]);
    // 設定 S 軸（水平）紋理的重複模式為重複（REPEAT）
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    // 設定 T 軸（垂直）紋理的重複模式為重複（REPEAT）
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    // 設定紋理放大時使用線性過濾
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    // 設定紋理縮小時使用線性過濾
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    // 將生成的圓形紋理數據傳遞給 OpenGL
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 64, 64, 0, GL_RGBA, GL_UNSIGNED_BYTE, circle);

    // 建立星形的紋理
    Create_Texture_Star();
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    glBindTexture(GL_TEXTURE_2D, TextureID[1]);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 64, 64, 0, GL_RGBA, GL_UNSIGNED_BYTE, star);

    // 建立地形的紋理
    Create_Texture_Land();
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    glBindTexture(GL_TEXTURE_2D, TextureID[2]);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 64, 64, 0, GL_RGBA, GL_UNSIGNED_BYTE, land);

    brick_pattern();
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    glBindTexture(GL_TEXTURE_2D, TextureID[3]);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 64, 64, 0, GL_RGBA, GL_UNSIGNED_BYTE, brick);
}
// 初始化
void init(){
    glClearColor(0.0, 0.0, 0.0, 1.0);     // 設定背景顏色為黑色
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);   // 清除顏色緩衝區和深度緩衝區
    glEnable(GL_DEPTH_TEST); // 啟用深度測試，以確保物件的遮擋關係正確顯示
    glEnable(GL_NORMALIZE);  // 啟用法向量正規化，確保縮放物件後的光照效果正確

    // ---創建圓形物件---
    // 檢查 sphere 是否為 NULL，若是，則創建新的圓球物件
    if(sphere == NULL) {
        sphere = gluNewQuadric(); // 創建一個新的圓球物件
        gluQuadricDrawStyle(sphere, GLU_FILL); // 設定為填充模式
        gluQuadricNormals(sphere, GLU_SMOOTH); // 設定法線為平滑
    }
    gluQuadricTexture(sphere, GL_TRUE);

    // 檢查 cylind 是否為 NULL，若是，則創建新的圓柱物件
    if(cylind == NULL) {
        cylind = gluNewQuadric(); // 創建一個新的圓柱物件
        gluQuadricDrawStyle(cylind, GLU_FILL); // 設定為填充模式
        gluQuadricNormals(cylind, GLU_SMOOTH); // 設定法線為平滑
    }
    gluQuadricTexture(cylind, GL_TRUE);
    
    set_texture();
    set_light();
    set_fog();
    loadSpriteTexture(); // 加載精靈圖

    cv = cos(5.0*PI/180.0);
    sv = sin(5.0*PI/180.0);

    eye[0] = Eye[0];
    eye[1] = Eye[1];
    eye[2] = Eye[2];
}

void draw_skydome() {
    // Skybox 顏色
    GLfloat sky_color_top[] = {0.0f, 0.5f, 1.0f};  // 天空頂部的顏色（淺藍）
    GLfloat sky_color_bottom[] = {0.8f, 0.9f, 1.0f};  // 天空底部的顏色（接近白色）

    GLfloat size = 100.0f; // Skybox 的邊長

    // 禁用深度測試，確保天空盒在背景
    glDisable(GL_DEPTH_TEST);

    // 禁用光照（天空盒通常不需要光照影響）
    glDisable(GL_LIGHTING);

    glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glBindTexture(GL_TEXTURE_2D, TextureID[1]);
    glMatrixMode(GL_TEXTURE);
    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
    glEnable(GL_TEXTURE_2D);

    glBegin(GL_POLYGON);
    // 上面 (Top)
    glColor3fv(sky_color_top); // 設定頂部顏色
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-size / 2, size / 2, -size / 2);  // 左下
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-size / 2, size / 2, size / 2);   // 左上
    glTexCoord2f(1.0f, 1.0f); glVertex3f(size / 2, size / 2, size / 2);    // 右上
    glTexCoord2f(1.0f, 0.0f); glVertex3f(size / 2, size / 2, -size / 2);   // 右下
    glEnd();

    glBegin(GL_QUADS);
    // 底面 (Bottom)
    glColor3fv(sky_color_bottom); // 設定底部顏色
    glVertex3f(-size / 2, -size / 2, -size / 2); // 左下
    glVertex3f(size / 2, -size / 2, -size / 2);  // 右下
    glVertex3f(size / 2, -size / 2, size / 2);   // 右上
    glVertex3f(-size / 2, -size / 2, size / 2);  // 左上

    // 前面 (Front)
    glColor3f(0.4f, 0.6f, 1.0f); // 適中顏色
    glVertex3f(-size / 2, -size / 2, size / 2);  // 左下
    glVertex3f(size / 2, -size / 2, size / 2);   // 右下
    glVertex3f(size / 2, size / 2, size / 2);    // 右上
    glVertex3f(-size / 2, size / 2, size / 2);   // 左上

    // 後面 (Back)
    glColor3f(0.4f, 0.6f, 1.0f); // 適中顏色
    glVertex3f(-size / 2, -size / 2, -size / 2); // 左下
    glVertex3f(-size / 2, size / 2, -size / 2);  // 左上
    glVertex3f(size / 2, size / 2, -size / 2);   // 右上
    glVertex3f(size / 2, -size / 2, -size / 2);  // 右下

    // 左面 (Left)
    glColor3f(0.2f, 0.5f, 0.9f); // 更深的藍色
    glVertex3f(-size / 2, -size / 2, -size / 2); // 左下
    glVertex3f(-size / 2, -size / 2, size / 2);  // 右下
    glVertex3f(-size / 2, size / 2, size / 2);   // 右上
    glVertex3f(-size / 2, size / 2, -size / 2);  // 左上

    // 右面 (Right)
    glColor3f(0.2f, 0.5f, 0.9f); // 更深的藍色
    glVertex3f(size / 2, -size / 2, -size / 2);  // 左下
    glVertex3f(size / 2, size / 2, -size / 2);   // 左上
    glVertex3f(size / 2, size / 2, size / 2);    // 右上
    glVertex3f(size / 2, -size / 2, size / 2);   // 右下

    glEnd();

    // 恢復深度測試與光照
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
}
void draw_volume() {
    // 定義視體積參數
    GLfloat nearDist = 1.5f;
    GLfloat farDist = 50.0f;
    GLfloat fovY = 90.0f*zoom;
    GLfloat aspect = (GLfloat)width / (GLfloat)height;

    // 計算近平面和遠平面的尺寸
    GLfloat nearHeight = 2.0f * tan(fovY * M_PI / 360.0f) * nearDist;
    GLfloat nearWidth = nearHeight * aspect;
    GLfloat farHeight = 2.0f * tan(fovY * M_PI / 360.0f) * farDist;
    GLfloat farWidth = farHeight * aspect;

    // 近平面與遠平面的頂點位置
    GLfloat nearPlane[4][3] = {
        {-nearDist * u[2][0] + (nearWidth / 2) * u[0][0] + (nearHeight / 2) * u[1][0],
        -nearDist * u[2][1] + (nearWidth / 2) * u[0][1] + (nearHeight / 2) * u[1][1],
        -nearDist * u[2][2] + (nearWidth / 2) * u[0][2] + (nearHeight / 2) * u[1][2]},
        {-nearDist * u[2][0] - (nearWidth / 2) * u[0][0] + (nearHeight / 2) * u[1][0],
        -nearDist * u[2][1] - (nearWidth / 2) * u[0][1] + (nearHeight / 2) * u[1][1],
        -nearDist * u[2][2] - (nearWidth / 2) * u[0][2] + (nearHeight / 2) * u[1][2]},
        {-nearDist * u[2][0] - (nearWidth / 2) * u[0][0] - (nearHeight / 2) * u[1][0],
        -nearDist * u[2][1] - (nearWidth / 2) * u[0][1] - (nearHeight / 2) * u[1][1],
        -nearDist * u[2][2] - (nearWidth / 2) * u[0][2] - (nearHeight / 2) * u[1][2]},
        {-nearDist * u[2][0] + (nearWidth / 2) * u[0][0] - (nearHeight / 2) * u[1][0],
        -nearDist * u[2][1] + (nearWidth / 2) * u[0][1] - (nearHeight / 2) * u[1][1],
        -nearDist * u[2][2] + (nearWidth / 2) * u[0][2] - (nearHeight / 2) * u[1][2]}
    };

    GLfloat farPlane[4][3] = {
        {-farDist * u[2][0] + (farWidth / 2) * u[0][0] + (farHeight / 2) * u[1][0],
        -farDist * u[2][1] + (farWidth / 2) * u[0][1] + (farHeight / 2) * u[1][1],
        -farDist * u[2][2] + (farWidth / 2) * u[0][2] + (farHeight / 2) * u[1][2]},
        {-farDist * u[2][0] - (farWidth / 2) * u[0][0] + (farHeight / 2) * u[1][0],
        -farDist * u[2][1] - (farWidth / 2) * u[0][1] + (farHeight / 2) * u[1][1],
        -farDist * u[2][2] - (farWidth / 2) * u[0][2] + (farHeight / 2) * u[1][2]},
        {-farDist * u[2][0] - (farWidth / 2) * u[0][0] - (farHeight / 2) * u[1][0],
        -farDist * u[2][1] - (farWidth / 2) * u[0][1] - (farHeight / 2) * u[1][1],
        -farDist * u[2][2] - (farWidth / 2) * u[0][2] - (farHeight / 2) * u[1][2]},
        {-farDist * u[2][0] + (farWidth / 2) * u[0][0] - (farHeight / 2) * u[1][0],
        -farDist * u[2][1] + (farWidth / 2) * u[0][1] - (farHeight / 2) * u[1][1],
        -farDist * u[2][2] + (farWidth / 2) * u[0][2] - (farHeight / 2) * u[1][2]}
    };

    // 繪製近平面
    glColor3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
        for (int i = 0; i < 4; ++i) {
            glVertex3f(nearPlane[i][0], nearPlane[i][1], nearPlane[i][2]);
        }
    glEnd();

    // 繪製遠平面
    glColor3f(0.0f, 0.0f, 1.0f);
    glBegin(GL_LINE_LOOP);
        for (int i = 0; i < 4; ++i) {
            glVertex3f(farPlane[i][0], farPlane[i][1], farPlane[i][2]);
        }
    glEnd();

    // 繪製連接線
    glColor3f(1.0f, 0.5f, 0.0f);
    glBegin(GL_LINES);
        for (int i = 0; i < 4; ++i) {
            glVertex3f(nearPlane[i][0], nearPlane[i][1], nearPlane[i][2]);
            glVertex3f(farPlane[i][0], farPlane[i][1], farPlane[i][2]);
        }
    glEnd();
}
void make_view(int x){      // 繪製正投影
    glMatrixMode(GL_MODELVIEW);  // 設定模型視圖矩陣模式
    glLoadIdentity();            // 重置模型視圖矩陣為單位矩陣

    switch(x) {
    case 4: // 透視投影
        gluLookAt(eye[0], eye[1], eye[2],               // 相機位置
                eye[0]-u[2][0], eye[1]-u[2][1], eye[2]-u[2][2], // 觀察目標
                u[1][0], u[1][1], u[1][2]);           // 相機上方向
        break;

    case 1: // X 軸平行視角
        gluLookAt(30.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);
        break;

    case 2: // Y 軸平行視角
        gluLookAt(0.0, 30.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0);
        break;

    case 3: // Z 軸平行視角
        gluLookAt(0.0, 0.0, 30.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);
        break;
    }
    glGetFloatv(GL_MODELVIEW_MATRIX, mtx);
    compute_ab_axes();
}
void make_projection(int x) {
    glMatrixMode(GL_PROJECTION); // 切換到投影矩陣模式
    glLoadIdentity(); // 重置投影矩陣為單位矩陣

    if (x == 4) { // 設定透視投影
        // 視角90度，寬高比為視窗比例，最近剪裁面1.5，最遠剪裁面50
        gluPerspective(90.0 * zoom, (double)width / (double)height, 1.5, 50.0);
    }
    else { // 設定正交投影
        if (width > height) { // 如果寬大於高
            // 根據縮放比例調整左右上下邊界
            glOrtho(-65.0 * zoom, 65.0 * zoom, -65.0 * (float)height / (float)width * zoom, 65.0 * (float)height / (float)width * zoom, -50.0, 100.0);
        }
        else { // 如果高大於寬
            // 根據縮放比例調整左右上下邊界
            glOrtho(-65.0 * (float)width / (float)height * zoom, 65.0 * (float)width / (float)height * zoom, -65.0 * zoom, 65.0 * zoom, -50.0, 100.0);
        }
    }

    glMatrixMode(GL_MODELVIEW); // 恢復到模型視圖矩陣模式
}
void draw_view(){           // 視角座標
    glMatrixMode(GL_MODELVIEW); // 設定模型視圖矩陣模式

    /*----Draw Eye position-----*/
    glPushMatrix(); // 保存當前矩陣，開始獨立繪製
    glTranslatef(eye[0], eye[1], eye[2]); // 將繪圖平移到視點位置
    glColor3f(0.0, 1.0, 0.0); // 設定視點的顏色為綠色
    glutWireSphere(1.0, 10, 10); // 繪製視點的線框球體，半徑為1.0，細分為10x10
    draw_volume();      // 繪製視體積
    glPopMatrix(); // 恢復矩陣狀態

    /*----Draw eye coord. axes -----*/
    glColor3f(1.0, 1.0, 0.0); /* Draw Xe */ // 設定顏色為黃色以表示Xe軸
    glBegin(GL_LINES); // 開始繪製Xe軸
        glVertex3f(eye[0], eye[1], eye[2]); // 起點在視點位置
        glVertex3f(eye[0]+20.0*u[0][0], eye[1]+20.0*u[0][1], eye[2]+20.0*u[0][2]); // 終點沿Xe方向
    glEnd();

    glColor3f(1.0, 0.0, 1.0); /* Draw Ye */ // 設定顏色為紫色以表示Ye軸
    glBegin(GL_LINES); // 開始繪製Ye軸
        glVertex3f(eye[0], eye[1], eye[2]); // 起點在視點位置
        glVertex3f(eye[0]+20.0*u[1][0], eye[1]+20.0*u[1][1], eye[2]+20.0*u[1][2]); // 終點沿Ye方向
    glEnd();

    glColor3f(0.0, 1.0, 1.0); /* Draw Ze */ // 設定顏色為青色以表示Ze軸
    glBegin(GL_LINES); // 開始繪製Ze軸
        glVertex3f(eye[0], eye[1], eye[2]); // 起點在視點位置
        glVertex3f(eye[0]+20.0*u[2][0], eye[1]+20.0*u[2][1], eye[2]+20.0*u[2][2]); // 終點沿Ze方向
    glEnd();
}
void draw_scene(){       //畫場景
    if(glIsEnabled(GL_LIGHTING)){
        draw_lightball();
    }

    draw_skydome();

    glPushMatrix();
        glEnable(GL_COLOR_MATERIAL);
        glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
        glNormal3f(0.0, 1.0, 0.0);

        draw_floor();       // 繪製地板
        draw_axes();        // 繪製坐標軸
        draw_obstacle();
    glPopMatrix();

    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
    glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glBindTexture(GL_TEXTURE_2D, TextureID[2]);

    draw_billboard(5.0 * 4.0, 3.0 * 4.0, 5.0, 8.0);
    draw_billboard(6.0 * 4.0, 5.0 * 4.0, 5.0, 8.0);
    draw_billboard(3.0 * 4.0, 6.0 * 4.0, 5.0, 8.0);
    draw_billboard(2.0 * 4.0, 7.0 * 4.0, 5.0, 8.0);
    draw_billboard(7.0 * 4.0, 2.0 * 4.0, 5.0, 8.0);

    if(glIsEnabled(GL_LIGHTING)){
        draw_spotlight();
    }

    glTranslatef(position[0], 0.0+jump_high, position[2]); // 將模型平移到指定位置
    glRotatef(self_ang, 0.0, 1.0, 0.0); // 將模型沿Y軸旋轉指定角度

    glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
    glMaterialf(GL_FRONT, GL_SHININESS, mat_shininess);

    glBindTexture(GL_TEXTURE_2D, TextureID[3]);
    glMatrixMode(GL_TEXTURE);
    glLoadIdentity();
    glTranslatef(ds, dt, 0.0);
    glMatrixMode(GL_MODELVIEW);
    draw_headAndtorso();
    draw_arm();
    draw_leg();

    if(airbomb_record==1){
        draw_airbomb();
    }

    if(ball_record==1){
        draw_ball();
    }

    drawSpriteFrame(objectX, objectY, 5.0f, 5.0f); // 精靈的大小為 0.2x0.2
}

void display(){
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); // 清除之前的畫面和深度緩衝區
    switch(style){
        case 0:
            // 透視投影
            make_view(4);
            make_projection(4);
            glViewport(width/2, 0, width/2, height/2);
            draw_scene();

            // X軸正投影
            make_view(1);
            make_projection(1);
            glViewport(0, height/2, width/2, height/2);
            draw_scene();
            make_view(1);
            draw_view();

            // Y軸正投影
            make_view(2);
            glViewport(width/2, height/2, width/2, height/2);
            draw_scene();
            make_view(2);
            draw_view();

            // Z軸正投影
            make_view(3);
            glViewport(0, 0, width/2, height/2);
            draw_scene();
            make_view(3);
            draw_view();
            break;

        case 1:
            make_view(1);
            make_projection(1);
            glViewport(0, 0, width, height);
            draw_scene();
            make_view(1);
            draw_view();
            break;

        case 2:
            make_view(2);
            glViewport(0, 0, width, height);
            draw_scene();
            make_view(2);
            draw_view();
            break;

        case 3:
            make_view(3);
            glViewport(0, 0, width, height);
            draw_scene();
            make_view(3);
            draw_view();
            break;

        case 4:
            glViewport(0, 0, width, height);
            make_view(4);
            make_projection(4);
            draw_scene();
            break;
    }

    glutSwapBuffers();  // 交換前後緩衝區，顯示新畫面
    return;
}
void reshape(int w, int h){
    width = w;
    height = h;

    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(90.0, (double) w/ (double) h, 1.5, 50.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int check_obstacle(){       // 檢查障礙物
    for(int i=0;i<5;i++){
        int up_bound=obs_pos[i][0]+2, down_bound=obs_pos[i][0]-2;
        int right_bound=obs_pos[i][2]+2, left_bound=obs_pos[i][2]-2;

        if((down_bound <= position[0] && position[0] <= up_bound) &&
            left_bound <= position[2] && position[2] <= right_bound){
                obs_num=i;
                return 1;
        }
    }
    return 0;
}

void jump(){                // 跳躍顯示
    for(int i=1;i<=5;i++){
        for(int j=0;j<50000000;j++){
            continue;
        }
        jump_high++;
        display();
    }

    for(int i=1;i<=5;i++){
        for(int j=0;j<50000000;j++){
            continue;
        }
        jump_high--;
        display();
    }
    jump_high=0;
    display();
}
void kneel(){               // 蹲下
    if(kneel_record==0){
        kneel_record=1;     // 記錄現在是蹲著的狀態
        for(int i=1;i<=50;i++){
            // 大腿往前
            lbig_leg--;
            rbig_leg--;

            // 小腿往後
            rlil_leg+=2;
            llil_leg+=2;

            // 身體位移往下
            jump_high-=0.02;
            display();
        }
    }
    else{
        kneel_record=0;
        for(int i=1;i<=50;i++){
            // 大腿往前
            lbig_leg++;
            rbig_leg++;

            // 小腿往後
            rlil_leg-=2;
            llil_leg-=2;

            // 身體位移往上
            jump_high+=0.02;
            display();
        }
    }
}
void grasp(){               // 抓東西
    if(grasp_record==1){
        for(int i=1;i<=1000;i++){      // 抓東西
            if(i<=500){          // 手漸漸伸直且彎腰
                // 右前臂向前，左前臂向前
                rup_arm-=0.15;
                lup_arm-=0.15;
                down_body-=0.1;
            }
            else{               // 手不放但腰挺起來
                obs_high+=0.02;
                down_body+=0.1;
            }
            display();
        }
    }
    else{
        for(int i=1;i<=1000;i++){      // 放東西
            if(i<=500){
                obs_high-=0.02;
                down_body-=0.1;       // 先彎腰
            }
            else{                   // 初始位置立正姿態
                // 左右前臂皆放回初始位置
                rup_arm+=0.15;
                lup_arm+=0.15;
                down_body+=0.1;
            }
            display();
        }
    }
}
void airbomb(){
    for(int i=1;i<=1000;i++){
        // 手打直
        lup_arm-=0.09;
        display();
    }

    airbomb_record=1;
    for(int i=1;i<=3000;i++){
        airbomb_pos=i;
        display();
    }
    airbomb_record=0;

    for(int i=1;i<=1000;i++){
        // 手打直
        lup_arm+=0.09;
        display();
    }
}
void ball(){
    ldown_arm-=90;
    display();
    for(int i=1;i<=1000;i++){      // 手放下
        // 手彎曲
        ldown_arm+=0.05;
        ball_pos-=0.12;
        display();
    }

    for(int i=1;i<=1000;i++){      // 手上升
        // 手彎曲
        ldown_arm-=0.05;
        ball_pos+=0.12;
        display();
    }
    ldown_arm=0;
    ball_record=0;
}

void keyboard(unsigned char key, int ix, int iy){
    int i;
    float  x[3], y[3], z[3];

    if(key=='Q'||key=='q'){     // 離開
        exit(0);
    }

    if(key=='W'){     // 往前
        if(run_record==1){
            if(acc<5){
                if(acc==4){
                    fprintf(stderr, "soooo fast!!!\n");
                }
                acc++;
            }
            position[2]+=acc;
            if(check_obstacle()){     // 偵測到有障礙物的話
                position[2]-=acc;
                acc=0;
            }
            run();
        }
        else{
            acc=0;
            position[2]+=1;
            if(check_obstacle()){     // 偵測到有障礙物的話
                position[2]-=1;
            }
            walk();
        }
    }
    if(key=='S'){     // 往後
        if(run_record==1){
            if(acc<5){
                acc++;
            }
            position[2]-=acc;
            if(check_obstacle()){     // 偵測到有障礙物的話
                position[2]+=acc;
                acc=0;
            }
            run();
        }
        else{
            acc=0;
            position[2]-=1;
            if(check_obstacle()){     // 偵測到有障礙物的話
                position[2]+=1;
            }
            walk();
        }
    }
    if(key=='A'){     // 以我的視角往左
        if(run_record==1){
            if(acc<5){
                acc++;
            }
            position[0]-=acc;
            if(check_obstacle()){     // 偵測到有障礙物的話
                position[0]+=acc;
                acc=0;
            }
            run();
        }
        else{
            acc=0;
            position[0]-=1;
            if(check_obstacle()){     // 偵測到有障礙物的話
                position[0]+=1;
            }
            walk();
        }
    }
    if(key=='D'){     // 以我的視角往右
        if(run_record==1){
            if(acc<5){
                acc++;
            }
            position[0]+=acc;
            if(check_obstacle()){     // 偵測到有障礙物的話
                position[0]-=acc;
                acc=0;
            }
            run();
        }
        else{
            acc=0;
            position[0]+=1;
            if(check_obstacle()){     // 偵測到有障礙物的話
                position[0]-=1;
            }
            walk();
        }
    }

    if(key=='R'){     // 旋轉
        self_ang+=15;
        walk();
    }
    if(key=='C'){     // 旋轉
        self_ang-=15;
        walk();
    }

    if(key=='J'){     // 跳躍
        jump();
    }
    if(key=='N'){     // 蹲下
        kneel();
    }
    
    if(key=='U'){     // 跑步
        if(run_record==0){
            run_record=1;
        }
        else{
            run_record=0;
            run_cnt=0;
        }
    }

    if(key=='G'){     // 抓東西
        if(grasp_record==0){
            grasp_record=1;
        }
        else{
            grasp_record=0;
        }
        if(check_obstacle()){
            fprintf(stderr, "I found sth.");
        }
        grasp();
    }
    // if(key=='f'||key=='F'){
    //     airbomb();
    // }
    
    if(key=='B'){
        if(ball_record==0){
            ball_record=1;
            ball();
        }
        else{
            ball_record=0;
            ldown_arm=0;
            lup_arm=0;
            display();
        }
    }
    
    
    // 視角
    if(key=='w'){           // 向上
        eyeDy += -0.5;
        for(i=0;i<3;i++) eye[i] += 0.5*u[1][i];
    }
    else if(key=='s'){      // 向下
        eyeDy += 0.5;
        for(i=0;i<3;i++) eye[i] -= 0.5*u[1][i];
    }
    else if(key=='a'){      // 向左
        eyeDx += 0.5;
        for(i=0;i<3;i++) eye[i] -= 0.5*u[0][i];
    }
    else if(key=='d'){      // 向右
        eyeDx += -0.5;
        for(i=0;i<3;i++) eye[i] += 0.5*u[0][i];
    }
    else if(key=='z'){      // 放大
        eyeDz += 0.5;        /* zoom in */
        for(i=0;i<3;i++) eye[i] -= 0.5*u[2][i];
    }
    else if(key=='x'){      // 縮小
        eyeDz += -0.5;       /* zoom out */
        for(i=0;i<3;i++) eye[i] += 0.5*u[2][i];
    }
    else if(key=='p'){             /* pitching */
        eyeAngx += 5.0;
        if(eyeAngx > 360.0) eyeAngx -= 360.0;
        y[0] = u[1][0]*cv - u[2][0]*sv;
        y[1] = u[1][1]*cv - u[2][1]*sv;
        y[2] = u[1][2]*cv - u[2][2]*sv;

        z[0] = u[2][0]*cv + u[1][0]*sv;
        z[1] = u[2][1]*cv + u[1][1]*sv;
        z[2] = u[2][2]*cv + u[1][2]*sv;

        for(i=0;i<3;i++){
            u[1][i] = y[i];
            u[2][i] = z[i];
        }
    }
    else if(key=='P'){          // 繞Ｘ軸轉
        eyeAngx += -5.0;
        if(eyeAngx<0.0) eyeAngx += 360.0;
        y[0] = u[1][0]*cv + u[2][0]*sv;
        y[1] = u[1][1]*cv + u[2][1]*sv;
        y[2] = u[1][2]*cv + u[2][2]*sv;

        z[0] = u[2][0]*cv - u[1][0]*sv;
        z[1] = u[2][1]*cv - u[1][1]*sv;
        z[2] = u[2][2]*cv - u[1][2]*sv;

        for(i=0;i<3;i++){
            u[1][i] = y[i];
            u[2][i] = z[i];
        }
    }
    else if(key=='h'){            /* heading */
        eyeAngy += 5.0;
        if(eyeAngy>360.0) eyeAngy -= 360.0;
        for(i=0;i<3;i++){
            x[i] = cv*u[0][i] - sv*u[2][i];
            z[i] = sv*u[0][i] + cv*u[2][i];
        }
        for(i=0;i<3;i++){
            u[0][i] = x[i];
            u[2][i] = z[i];
        }
    }
    else if(key=='H'){          // 繞Ｙ軸轉
        eyeAngy += -5.0;
        if(eyeAngy<0.0) eyeAngy += 360.0;
        for(i=0;i<3;i++){
            x[i] = cv*u[0][i] + sv*u[2][i];
            z[i] = -sv*u[0][i] + cv*u[2][i];
        }
        for(i=0;i<3;i++){
            u[0][i] = x[i];
            u[2][i] = z[i];
        }
    }
    else if(key=='o'){            /* rolling */
        eyeAngz += 5.0;
        if(eyeAngz>360.0) eyeAngz -= 360.0;
        for(i=0;i<3;i++){
            x[i] = cv*u[0][i] - sv*u[1][i];
            y[i] = sv*u[0][i] + cv*u[1][i];
        }
        for(i=0;i<3;i++){
            u[0][i] = x[i];
            u[1][i] = y[i];
        }
    }
    else if(key=='O'){          // 繞Ｚ軸轉
        eyeAngz += -5.0;
        if(eyeAngz<0.0) eyeAngz += 360.0;
        for(i=0;i<3;i++){
            x[i] = cv*u[0][i] + sv*u[1][i];
            y[i] = -sv*u[0][i] + cv*u[1][i];
        }
        for(i=0;i<3;i++){
            u[0][i] = x[i];
            u[1][i] = y[i];
        }
    }
    else if(key=='0'){
	    style = 0;
    }
    else if(key=='1'){
	    style = 1;
    }
    else if(key=='2'){
	    style = 2;
    }
    else if(key=='3'){
	    style = 3;
    }
    else if(key=='4'){
	    style = 4;
    }
    else if (key == '-') {
        if (zoom < 5.0) {
            zoom += 0.1f;  // 增加縮放比例
        }
    }
    else if (key == '+') {
        if (zoom > 0.5) {
            zoom -= 0.1f;  // 減少縮放比例
        }
    }
    
    // 光源
    if (key == '5') {
        if(record_lit){
            record_lit = 0;
            glDisable(GL_LIGHT0);
        }
        else{
            record_lit = 1;
            glEnable(GL_LIGHT0);
        }
    }
    else if (key == '6') {
        if(record_lit1){
            record_lit1 = 0;
            glDisable(GL_LIGHT1);
        }
        else{
            record_lit1 = 1;
            glEnable(GL_LIGHT1);
        }
    }
    else if (key == '7') {
        glDisable(GL_LIGHTING);
    }
    else if (key == '8') {
        glEnable(GL_LIGHTING);
        glShadeModel(GL_SMOOTH);
    }
    else if (key == '9') {
        glEnable(GL_LIGHTING);
        glShadeModel(GL_FLAT);
    }
    else if (key == 'l') {
        if(record_spotlight){
            record_spotlight = 0;
            glDisable(GL_LIGHT2);
        }
        else{
            record_spotlight = 1;
            glEnable(GL_LIGHT2);
        }
    }
    
    /*---Rotate light position by SPACE key ----*/
    if (key == ' ') lit1_angle += 5.0;
    else if(key == 'i'){
        if(lit2_cutoff < 90)
            lit2_cutoff+=5;
        
        fprintf(stderr,"lit2_cutoff = %f\n", lit2_cutoff);
        glLightf(GL_LIGHT2, GL_SPOT_CUTOFF, lit2_cutoff);

    }
    else if(key == 'k'){
        if(lit2_cutoff>15)
            lit2_cutoff-=5;
        fprintf(stderr,"lit2_cutoff = %f\n", lit2_cutoff);
        glLightf(GL_LIGHT2, GL_SPOT_CUTOFF, lit2_cutoff);
    }

    if(key == 't'){     // 改光源顏色強度
        lightmode++;
        lightmode=lightmode % 3;
        fprintf(stderr, "lightmode = lit%d\n", lightmode);
    }

    if(lightmode == 0){
        if(key == 'r'){
            if(lit_diffuse[0] < 0) lit_diffuse[0]++;
            lit_diffuse[0]-=0.1;
            fprintf(stderr, "r = %f\n", lit_diffuse[0]);
        }
        else if(key == 'g'){
            if(lit_diffuse[1] < 0) lit_diffuse[1]++;
            lit_diffuse[1]-=0.1;
            fprintf(stderr, "g = %f\n", lit_diffuse[1]);
        }
        else if(key == 'b'){
            if(lit_diffuse[2] < 0) lit_diffuse[2]++;
            lit_diffuse[2]-=0.1;
            fprintf(stderr, "b = %f\n", lit_diffuse[2]);
        }
        else if(key == 'c'){
            if(lit_diffuse[0] < 1 || lit_diffuse[1] < 1|| lit_diffuse[2] < 1){
                lit_diffuse[0]+=0.1;
                lit_diffuse[1]+=0.1;
                lit_diffuse[2]+=0.1;
            }
        }
        else if(key == 'v'){
            if(lit_diffuse[0] > 0 || lit_diffuse[1] > 0|| lit_diffuse[2] > 0){
                lit_diffuse[0]-=0.1;
                lit_diffuse[1]-=0.1;
                lit_diffuse[2]-=0.1;
            }
        }
        glLightfv(GL_LIGHT0, GL_DIFFUSE, lit_diffuse);
    }
    else if(lightmode == 1){
        if(key == 'r'){
            if(lit1_diffuse[0] < 0) lit1_diffuse[0]++;
            lit1_diffuse[0]-=0.1;
            fprintf(stderr, "r = %f\n", lit1_diffuse[0]);
        }
        else if(key == 'g'){
            if(lit1_diffuse[1] < 0) lit1_diffuse[1]++;
            lit1_diffuse[1]-=0.1;
            fprintf(stderr, "g = %f\n", lit1_diffuse[1]);
        }
        else if(key == 'b'){
            if(lit1_diffuse[2] < 0) lit1_diffuse[2]++;
            lit1_diffuse[2]-=0.1;
            fprintf(stderr, "b = %f\n", lit1_diffuse[2]);
        }
        else if(key == 'c'){
            if(lit1_diffuse[0] < 1 || lit1_diffuse[1] < 1|| lit1_diffuse[2] < 1){
                lit1_diffuse[0]+=0.1;
                lit1_diffuse[1]+=0.1;
                lit1_diffuse[2]+=0.1;
            }
        }
        else if(key == 'v'){
            if(lit1_diffuse[0] > 0 || lit1_diffuse[1] > 0|| lit1_diffuse[2] > 0){
                lit1_diffuse[0]-=0.1;
                lit1_diffuse[1]-=0.1;
                lit1_diffuse[2]-=0.1;
            }
        }
        glLightfv(GL_LIGHT1, GL_DIFFUSE, lit1_diffuse);
    }
    else{
        if(key == 'r'){
            if(lit2_diffuse[0] < 0) lit2_diffuse[0]++;
            lit2_diffuse[0]-=0.1;
            fprintf(stderr, "r = %f\n", lit2_diffuse[0]);
        }
        else if(key == 'g'){
            if(lit2_diffuse[1] < 0) lit2_diffuse[1]++;
            lit2_diffuse[1]-=0.1;
            fprintf(stderr, "g = %f\n", lit2_diffuse[1]);
        }
        else if(key == 'b'){
            if(lit2_diffuse[2] < 0) lit2_diffuse[2]++;
            lit2_diffuse[2]-=0.1;
            fprintf(stderr, "b = %f\n", lit2_diffuse[2]);
        }
        else if(key == 'c'){
            if(lit2_diffuse[0] < 1 || lit2_diffuse[1] < 1|| lit2_diffuse[2] < 1){
                lit2_diffuse[0]+=0.1;
                lit2_diffuse[1]+=0.1;
                lit2_diffuse[2]+=0.1;
            }
        }
        else if(key == 'v'){
            if(lit2_diffuse[0] > 0 || lit2_diffuse[1] > 0|| lit2_diffuse[2] > 0){
                lit2_diffuse[0]-=0.1;
                lit2_diffuse[1]-=0.1;
                lit2_diffuse[2]-=0.1;
            }
        }
        glLightfv(GL_LIGHT2, GL_DIFFUSE, lit2_diffuse);
    }
    
    // 材質
    if (key == 'f'){
        lightmode = 5;
    }
    if(lightmode == 5){     // 跟光源共用同一模式但是調整的是霧
        switch (key) {
            case 'r': // 設置霧顏色為紅色
                if(fogColor[0] < 0) fogColor[0]++;
                fogColor[0]-=0.1;
                glFogfv(GL_FOG_COLOR, fogColor);  // 更新霧顏色
                fprintf(stderr, "r = %f\n", fogColor[0]);
                break;
            case 'g': // 設置霧顏色為綠色
                if(fogColor[1] < 0) fogColor[1]++;
                fogColor[1]-=0.1;
                glFogfv(GL_FOG_COLOR, fogColor);  // 更新霧顏色
                fprintf(stderr, "r = %f\n", fogColor[1]);
                break;
            case 'b': // 設置霧顏色為藍色
                if(fogColor[2] < 0) fogColor[2]++;
                fogColor[2]-=0.1;
                glFogfv(GL_FOG_COLOR, fogColor);  // 更新霧顏色
                fprintf(stderr, "r = %f\n", fogColor[2]);
                break;
            case 'e': // 切換指數霧模式
                if(recordfogmode == 0){
                    changeFogMode(GL_EXP);
                    recordfogmode = 1;
                }
                else{
                    changeFogMode(GL_LINEAR);
                    recordfogmode = 0;
                }
                break;
            case 'n': // 改變霧的密度
                changeFogDensity(fogDensity + 0.01f);  // 增加霧的密度
                break;
            case 'u': // 改變霧的密度
                changeFogDensity(fogDensity - 0.01f);  // 減少霧的密度
                break;
            default:
                break;
        }
    }
    
    if (key == 'Z') {
        ds += 0.1;
        if (ds > 1.0) ds = ds - 1.0;
    }
    display();
}

int main(int argc, char **argv){
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE| GLUT_RGB| GLUT_DEPTH);

    glutInitWindowSize(width, height);
    glutCreateWindow("Model");
    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);

    glutTimerFunc((int)frameDuration, updateAnimation, 0);

    glutMainLoop();
}