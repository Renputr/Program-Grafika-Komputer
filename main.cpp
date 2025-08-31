#include <windows.h>
#include <glut.h> 
#include <math.h>
#include <algorithm>

// Variabel transformasi kamera dan objek
float angle = 0.0f;
float posX = 0.0f, rotX = 0.0f;
float posY = 0.0f, rotY = 0.0f;
float posZ = 5.0f, rotZ = -1.0f;

float objectAngleX = 0.0f;
float objectAngleY = 0.0f;
float objectAngleZ = 0.0f;

float objectScaleX = 1.0f;
float objectScaleY = 1.0f;
float objectScaleZ = 1.0f;

float objectPositionX = 0.0f;
float objectPositionY = -0.5f; // Sedikit turun untuk posisi teko
float objectPositionZ = 0.0f;

// Variabel untuk pencahayaan
GLfloat light_position[] = { 1.0, 1.0, 1.0, 0.0 };
GLfloat light_diffuse[] = { 1.0, 1.0, 1.0, 1.0 };
GLfloat light_specular[] = { 1.0, 1.0, 1.0, 1.0 };
GLfloat light_ambient[] = { 0.2, 0.2, 0.2, 1.0 };

// Material properties
GLfloat mat_ambient[] = { 0.0, 0.3, 0.0, 1.0 };
GLfloat mat_diffuse[] = { 0.0, 0.8, 0.0, 1.0 };
GLfloat mat_specular[] = { 0.7, 0.7, 0.7, 1.0 };
GLfloat mat_shininess[] = { 50.0 };

// Pilihan bentuk objek (0: teapot, 1: ceret custom)
int objectType = 0;

#define PHI 3.141592654
#define SCREEN_WIDTH 480
#define SCREEN_HEIGHT 480

// Tipe data untuk vektor 3D
struct Vec3 {
    float X, Y, Z;
    Vec3(float x, float y, float z) : X(x), Y(y), Z(z) {}
    Vec3() {}
    ~Vec3() {}
};

// Menggambar objek teapot bawaan
void drawTeapot() {
    glPushMatrix();
    glTranslatef(objectPositionX, objectPositionY, objectPositionZ);
    glScalef(objectScaleX, objectScaleY, objectScaleZ);
    glRotatef(objectAngleX, 1.0f, 0.0f, 0.0f);
    glRotatef(objectAngleY, 0.0f, 1.0f, 0.0f);
    glRotatef(objectAngleZ, 0.0f, 0.0f, 1.0f);
    
    // Set material properties for shiny green teapot
    glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);
    
    glutSolidTeapot(0.75); // Ukuran teapot
    glPopMatrix();
}

// Menggambar ceret/teko custom dengan primitive shapes
void drawCustomTeapot() {
    glPushMatrix();
    glTranslatef(objectPositionX, objectPositionY, objectPositionZ);
    glScalef(objectScaleX, objectScaleY, objectScaleZ);
    glRotatef(objectAngleX, 1.0f, 0.0f, 0.0f);
    glRotatef(objectAngleY, 0.0f, 1.0f, 0.0f);
    glRotatef(objectAngleZ, 0.0f, 0.0f, 1.0f);
    
    // Set material properties
    glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);
    
    // Badan utama teko (silinder)
    GLUquadricObj *cylinder = gluNewQuadric();
    gluQuadricDrawStyle(cylinder, GLU_FILL);
    gluQuadricNormals(cylinder, GLU_SMOOTH);
    
    // Body (silinder)
    glPushMatrix();
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(cylinder, 0.6, 0.6, 0.8, 32, 32);
    glPopMatrix();
    
    // Tutup bawah (disk)
    glPushMatrix();
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    glTranslatef(0.0f, 0.0f, 0.8f);
    gluDisk(cylinder, 0.0, 0.6, 32, 32);
    glPopMatrix();
    
    // Tutup atas (disk)
    glPushMatrix();
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluDisk(cylinder, 0.0, 0.6, 32, 32);
    glPopMatrix();
    
    // Leher teko (silinder)
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, -0.2f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(cylinder, 0.2, 0.2, 0.3, 32, 32);
    glPopMatrix();
    
    // Mulut/pipa teko (silinder)
    glPushMatrix();
    glTranslatef(0.6f, 0.0f, -0.1f);
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    gluCylinder(cylinder, 0.1, 0.1, 0.6, 32, 32);
    glPopMatrix();
    
    // Gagang teko (torus)
    glPushMatrix();
    glTranslatef(-0.5f, 0.0f, -0.2f);
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    glutSolidTorus(0.05, 0.2, 32, 32);
    glPopMatrix();
    
    gluDeleteQuadric(cylinder);
    glPopMatrix();
}

// Fungsi tampilan
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    gluLookAt(posX, posY, posZ, posX + rotX, posY + rotY, posZ + rotZ, 0.0f, 1.0f, 0.0f);
    
    // Draw either teapot or custom teapot based on selection
    if (objectType == 0) {
        drawTeapot();
    } else {
        drawCustomTeapot();
    }
    
    glutSwapBuffers();
}

// Inisialisasi awal
void init(void) {
    glClearColor(0.0, 1.0, 0.0, 0.0); // Set background ke putih
    
    // Setup pencahayaan
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glLightfv(GL_LIGHT0, GL_POSITION, light_position);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, light_specular);
    glLightfv(GL_LIGHT0, GL_AMBIENT, light_ambient);
    
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_COLOR_MATERIAL);
    glEnable(GL_NORMALIZE);
    
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0f, (GLfloat)SCREEN_WIDTH/(GLfloat)SCREEN_HEIGHT, 0.1f, 100.0f);
    
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// Reshape saat layar diubah
void reshape(int w, int h) {
    glViewport(0, 0, (GLsizei)w, (GLsizei)h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0f, (GLfloat)w/(GLfloat)h, 0.1f, 100.0f);
    glMatrixMode(GL_MODELVIEW);
}

// Keyboard biasa
void keyboard1(unsigned char key, int x, int y) {
    float fraction = 0.5f;
    switch (key) {
        // Object position controls
        case 'w': objectPositionY += fraction; break;
        case 's': objectPositionY -= fraction; break;
        case 'a': objectPositionX -= fraction; break;
        case 'd': objectPositionX += fraction; break;
        case 'q': objectPositionZ += fraction; break;
        case 'e': objectPositionZ -= fraction; break;
        
        // Object scale controls
        case 't': objectScaleY += 0.1f; break;
        case 'g': objectScaleY = std::max(objectScaleY - 0.1f, 0.1f); break;
        case 'f': objectScaleX += 0.1f; break;
        case 'h': objectScaleX = std::max(objectScaleX - 0.1f, 0.1f); break;
        case 'r': objectScaleZ += 0.1f; break;
        case 'y': objectScaleZ = std::max(objectScaleZ - 0.1f, 0.1f); break;
        
        // Object rotation controls
        case 'i': objectAngleX += 5.0f; break;
        case 'k': objectAngleX -= 5.0f; break;
        case 'j': objectAngleY -= 5.0f; break;
        case 'l': objectAngleY += 5.0f; break;
        case 'u': objectAngleZ += 5.0f; break;
        case 'o': objectAngleZ -= 5.0f; break;
        
        // Camera controls
        case 'z': posZ -= 0.5f; break;
        case 'x': posZ += 0.5f; break;
        
        // Switch between teapot and custom teapot
        case 'p': objectType = (objectType + 1) % 2; break;
        
        case 27: exit(0); break; // ESC
    }
    glutPostRedisplay();
}

// Fungsi utama
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
    glutInitWindowSize(SCREEN_WIDTH, SCREEN_HEIGHT);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("NAMA / NIM - PRAKTIKUM 4 GRAFIKA KOMPUTER - TEAPOT");
    
    init();
    
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard1);
    
    glutMainLoop();
    return 0;
}
