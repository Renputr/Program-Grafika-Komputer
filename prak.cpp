#include <windows.h>
#include <glut.h>

#define SCREEN_WIDTH 480
#define SCREEN_HEIGHT 480

// posisi sumber cahaya utk orthogonal
float position[] = {0.0f, 100.0f, 100.0f, 1.0f}; // Adjusted Z for better frontal lighting

// inisialisasi variabel untuk transformasi seperti translasi, rotasi atau scaling
// float angle = 0.0f;					// sudut transformasi kamera (tidak terpakai di kode ini)
float posX = 0.0f, rotX =  0.0f;	// posisi kamera di sumbu X
float posY = 0.0f, rotY =  0.0f;	// posisi kamera di sumbu Y
float posZ = 150.0f, rotZ = -1.0f; // Adjusted posZ for better initial view of teapots with glOrtho

float objectAngleX = 0.0f;			// sudut tranformasi obyek di sumbu X
float objectAngleY = 0.0f;			// sudut tranformasi obyek di sumbu Y
// float objectAngleZ = 0.0f;			// sudut tranformasi obyek di sumbu Z (tidak terpakai)

// fungsi untuk menggambar obyek teko
void drawObject()
{
	// Global rotation untuk semua teko (dikontrol via keyboard)
	glPushMatrix();
	glRotatef(objectAngleY, 0.0f, 1.0f, 0.0f);
	glRotatef(objectAngleX, 1.0f, 0.0f, 0.0f);

	float teapotSize = 50.0f; // Ukuran teko
	float spacing = teapotSize * 3.5f; // Jarak antar teko

	// Teapot 1: Kiri Atas, Biru Tua
	glPushMatrix();
	glTranslatef(-spacing / 2.0f, spacing / 2.0f, 0.0f);
	glRotatef(90.0f, 1.0f, 0.0f, 0.0f); 
	glColor3f(0.0f, 0.0f, 0.8f); 
	//glutSolidTeapot(teapotSize);
	glutSolidCube(50.0f);
	glPopMatrix();

	// Teapot 2: Kanan Atas, Cyan
	glPushMatrix();
	glTranslatef(spacing / 2.0f, spacing / 2.0f, 0.0f);
	glRotatef(-90.0f, 1.0f, 0.0f, 0.0f); 
	glColor3f(0.0f, 1.0f, 1.0f);
	glutSolidTeapot(teapotSize);
	glPopMatrix();

	// Teapot 3: Kiri Bawah, Kuning
	glPushMatrix();
	glTranslatef(-spacing / 2.0f, -spacing / 2.0f, 0.0f);
	// Rotasi agar teko menghadap ke kiri (melihat sisi kiri teko)
	glRotatef(-90.0f, 0.0f, 1.0f, 0.0f);
	glColor3f(1.0f, 1.0f, 0.0f); // Kuning
	glutSolidTeapot(teapotSize);
	glPopMatrix();

	// Teapot 4: Kanan Bawah, Pink/Magenta
	glPushMatrix();
	glTranslatef(spacing / 2.0f, -spacing / 2.0f, 0.0f);
	// Rotasi agar teko menghadap ke kanan (melihat sisi kanan teko)
	glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
	glColor3f(1.0f, 0.0f, 1.0f);
	glutSolidTeapot(teapotSize);
	glPopMatrix();

	glPopMatrix(); // Pop matrix global rotation
}

// taruh semua obyek yang akan digambar di fungsi display()
void display()
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glLoadIdentity();

	gluLookAt(posX, posY, posZ, posX + rotX, posY + rotY, posZ + rotZ, 0.0f, 1.0f, 0.0f);

	drawObject();
	
	glutSwapBuffers();
}

// inisialisasikan variabel, pencahayaan, tekstur dan pengaturan kamera pandang di fungsi init()
void init(void)
{
	glClearColor(1.0, 1.0, 1.0, 0.0);
	glEnable(GL_DEPTH_TEST);
	glMatrixMode(GL_PROJECTION);		
	glLoadIdentity();
	// Menggunakan glOrtho seperti sebelumnya, pastikan objek terlihat
	glOrtho((GLfloat)-SCREEN_WIDTH/2, (GLfloat)SCREEN_WIDTH/2, 
            (GLfloat)-SCREEN_HEIGHT/2, (GLfloat)SCREEN_HEIGHT/2, 
            1.0, 300.0); // Increased far plane to ensure teapots at posZ are visible
	glMatrixMode(GL_MODELVIEW);				
	glLoadIdentity();						
	
	// Aktifkan pencahayaan
	glEnable(GL_LIGHTING);
	glEnable(GL_COLOR_MATERIAL); // Memungkinkan glColor untuk mengatur warna material
	glEnable(GL_LIGHT0);
	// Atur posisi sumber cahaya
	glLightfv(GL_LIGHT0, GL_POSITION, position);

    // Optional: Define material properties for better reflection if needed
    // GLfloat mat_specular[] = { 1.0, 1.0, 1.0, 1.0 };
    // GLfloat mat_shininess[] = { 50.0 };
    // glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
    // glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);
}

// fungsi ini digunakan bila layar akan diresize (default)
void reshape(int w, int h)
{
	glViewport(0, 0, (GLsizei)w, (GLsizei)h);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho((GLfloat)-w/2, (GLfloat)w/2, (GLfloat)-h/2, (GLfloat)h/2, 1.0, 300.0); // Match far plane with init
	glMatrixMode(GL_MODELVIEW);
}

// fungsi untuk mengatur masukan dari keyboard 
void keyboard(int key, int x, int y)
{
	float fraction = 2.0f; // Increased fraction for noticeable zoom with current posZ

	switch (key){
	case GLUT_KEY_LEFT:
		objectAngleY -= 5.0f; // Increased rotation step
		glutPostRedisplay();
		break;
	case GLUT_KEY_RIGHT:		
		objectAngleY += 5.0f; // Increased rotation step
		glutPostRedisplay();
		break;
	case GLUT_KEY_UP:		
		objectAngleX -= 5.0f; // Increased rotation step
		glutPostRedisplay();
		break;
	case GLUT_KEY_DOWN:		
		objectAngleX += 5.0f; // Increased rotation step
		glutPostRedisplay();
		break;
	case GLUT_KEY_PAGE_UP: // Zoom in
        // For Ortho projection, zoom is often achieved by scaling the ortho box
        // or moving objects. Here, we move the camera on Z.
        // Ensure posZ doesn't go too close or beyond near plane.
        if (posZ - (rotZ * fraction) > 1.0f) { // rotZ is -1, so posZ + fraction
             posZ += rotZ * fraction; // This will actually be posZ -= fraction
        }
		glutPostRedisplay();
		break;
	case GLUT_KEY_PAGE_DOWN: // Zoom out
		posZ -= rotZ * fraction; // This will actually be posZ += fraction
		glutPostRedisplay();
		break;
	}
}

// timer untuk animasi (gunakan bila perlu)
/*
void timer(int value)
{
	glutPostRedisplay();
	glutTimerFunc(55, timer, 0);
}
*/

// program utama
int main(int argc, char** argv)
{
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);

	glutInitWindowSize(SCREEN_WIDTH, SCREEN_HEIGHT);
	glutInitWindowPosition(100, 100);
	glutCreateWindow("NAMA / NIM - PRAKTIKUM GRAFIKA KOMPUTER - TEAPOTS"); // Jangan lupa ganti NAMA/NIM
	
	init();

	glutDisplayFunc(display);
	glutReshapeFunc(reshape);
	glutSpecialFunc(keyboard);
	//glutTimerFunc(0, timer, 0); // aktifkan timer bila perlu

	glutMainLoop();

	return 0;
}
