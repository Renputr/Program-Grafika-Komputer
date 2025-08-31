// Septia Nenengsih
// 2300018239
#include <windows.h>
#include <glut.h>
#include <cmath>

// Definisi Konstanta
#define SCREEN_WIDTH 480
#define SCREEN_HEIGHT 480
#define NUM_POINTS 6

// Struktur untuk Vektor 3D
struct Vec3
{
    float X;
    float Y;
    float Z;
    Vec3(float x, float y, float z) : X(x), Y(y), Z(z) {}
    Vec3() : X(0.0f), Y(0.0f), Z(0.0f) {}
};

// Fungsi untuk menghitung titik pada kurva Catmull-Rom
Vec3 catmullRom(float t, const Vec3& p0, const Vec3& p1, const Vec3& p2, const Vec3& p3)
{
    float t2 = t * t;
    float t3 = t2 * t;

    float x = 0.5f * ( (2 * p1.X) + (-p0.X + p2.X) * t + (2 * p0.X - 5 * p1.X + 4 * p2.X - p3.X) * t2 + (-p0.X + 3 * p1.X - 3 * p2.X + p3.X) * t3 );
    float y = 0.5f * ( (2 * p1.Y) + (-p0.Y + p2.Y) * t + (2 * p0.Y - 5 * p1.Y + 4 * p2.Y - p3.Y) * t2 + (-p0.Y + 3 * p1.Y - 3 * p2.Y + p3.Y) * t3 );
    float z = 0.5f * ( (2 * p1.Z) + (-p0.Z + p2.Z) * t + (2 * p0.Z - 5 * p1.Z + 4 * p2.Z - p3.Z) * t2 + (-p0.Z + 3 * p1.Z - 3 * p2.Z + p3.Z) * t3 );

    return Vec3(x, y, z);
}

// Fungsi untuk menggambar kurva Catmull-Rom yang melewati titik-titik kontrol
void drawCatmullRomSpline(const Vec3 points[], int numPoints, int segments)
{
    glBegin(GL_LINE_STRIP);
    for (int i = 0; i < numPoints - 1; ++i)
    {
        Vec3 p0 = (i > 0) ? points[i - 1] : points[i];
        Vec3 p1 = points[i];
        Vec3 p2 = points[i + 1];
        Vec3 p3 = (i < numPoints - 2) ? points[i + 2] : points[i + 1];

        for (int j = 0; j <= segments; ++j)
        {
            float t = static_cast<float>(j) / segments;
            Vec3 point = catmullRom(t, p0, p1, p2, p3);
            glVertex3f(point.X, point.Y, point.Z);
        }
    }
    glEnd();
}

// Variabel Transformasi Kamera dan Objek (dihapus yang tidak perlu)
float posX = 0.0f, rotX = 0.0f;
float posY = 0.0f, rotY = 0.0f;
float posZ = 5.0f, rotZ = -1.0f;

// Fungsi untuk Menggambar Objek
void drawObject()
{
    // Titik Kontrol Kiri (6 titik)
    Vec3 leftPoints[NUM_POINTS] = {
        {-6.0f, -4.0f, 0.0f},
        {-4.5f, -2.0f, 0.0f},
        {-3.0f, 1.5f, 0.0f},
        {-1.5f, 3.5f, 0.0f},
        {0.0f, 4.5f, 0.0f},
        {1.5f, 5.0f, 0.0f}
    };

    // Gambar Titik Kontrol Kiri (Biru)
    glColor3f(0.0f, 0.0f, 1.0f);
    glPointSize(7.0f);
    glBegin(GL_POINTS);
        for (int i = 0; i < NUM_POINTS; ++i)
            glVertex3f(leftPoints[i].X, leftPoints[i].Y, leftPoints[i].Z);
    glEnd();

    // Gambar Kurva Catmull-Rom Kiri (Merah)
    glColor3f(1.0f, 0.0f, 0.0f);
    drawCatmullRomSpline(leftPoints, NUM_POINTS, 50);

    // Titik Kontrol Kanan (6 titik - pola yang dicerminkan)
    Vec3 rightPoints[NUM_POINTS] = {
	    {10.0f, -4.0f, 0.0f},
	    {8.5f, -2.0f, 0.0f},
	    {7.0f, 1.5f, 0.0f},
	    {5.5f, 3.5f, 0.0f},
	    {4.0f, 4.5f, 0.0f},
	    {2.5f, 5.0f, 0.0f}
	};

    // Gambar Titik Kontrol Kanan (Biru)
    glColor3f(0.0f, 0.0f, 1.0f);
    glPointSize(7.0f);
    glBegin(GL_POINTS);
        for (int i = 0; i < NUM_POINTS; ++i)
            glVertex3f(rightPoints[i].X, rightPoints[i].Y, rightPoints[i].Z);
    glEnd();

    // Gambar Kurva Catmull-Rom Kanan (Merah)
    glColor3f(1.0f, 0.0f, 0.0f);
    drawCatmullRomSpline(rightPoints, NUM_POINTS, 50);
}

// Fungsi Display
void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    gluLookAt(posX, posY, posZ, posX + rotX, posY + rotY, posZ + rotZ, 0.0f, 1.0f, 0.0f);

    drawObject();

    glutSwapBuffers();
}

// Fungsi Inisialisasi
void init(void)
{
    glClearColor(0.0, 0.0, 0.0, 0.0);
    glEnable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-7.0, 7.0, -6.0, 6.0, 1.0, 100.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(0.0, 0.0, 5.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);
}

// Fungsi Reshape
void reshape(int w, int h)
{
    glViewport(0, 0, (GLsizei)w, (GLsizei)h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    if (h == 0) h = 1;
    GLfloat aspect = (GLfloat)w / (GLfloat)h;
    glOrtho(-7.0 * aspect, 7.0 * aspect, -6.0, 6.0, 1.0, 100.0);
    glMatrixMode(GL_MODELVIEW);
}

// Fungsi Keyboard (Special Keys)
void keyboard(int key, int x, int y)
{
    float fraction = 0.1f;
    switch (key)
    {
        case GLUT_KEY_LEFT:
            // Dihapus karena tidak lagi memutar seluruh objek
            glutPostRedisplay();
            break;
        case GLUT_KEY_RIGHT:
            // Dihapus karena tidak lagi memutar seluruh objek
            glutPostRedisplay();
            break;
        case GLUT_KEY_UP:
            // Dihapus karena tidak lagi memutar seluruh objek
            glutPostRedisplay();
            break;
        case GLUT_KEY_DOWN:
            // Dihapus karena tidak lagi memutar seluruh objek
            glutPostRedisplay();
            break;
        case GLUT_KEY_PAGE_UP:
            posX += rotX * fraction;
            posZ += rotZ * fraction;
            glutPostRedisplay();
            break;
        case GLUT_KEY_PAGE_DOWN:
            posX -= rotX * fraction;
            posZ -= rotZ * fraction;
            glutPostRedisplay();
            break;
    }
}

// Fungsi Timer (tidak digunakan saat ini)
void timer(int value)
{
    glutPostRedisplay();
    glutTimerFunc(55, timer, 0);
}

// Fungsi Utama
int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
    glutInitWindowSize(480, 480);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Septia Nenengsih / 239 - POST 3 PRAKTIKUM GRAFIKA KOMPUTER");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutSpecialFunc(keyboard);
    // glutTimerFunc(0, timer, 0);

    glutMainLoop();

    return 0;
}