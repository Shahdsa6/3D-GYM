#include <GL/glut.h>
#include <math.h>
int var = 0;
double th = 0;
double Ex = 0, Ez = 0;

void keyboard(unsigned char key, int x, int y)
{
	switch (key)
	{
	case VK_ESCAPE: /* Escape key */
		exit(0);
		break;

	default:
		break;
	}
}

void Special(int key, int x, int y)
{
	switch (key)
	{
	case GLUT_KEY_RIGHT:
		th += 0.05;
		break;
	case GLUT_KEY_LEFT:
		th -= 0.05;
		break;
	case GLUT_KEY_UP:
		Ex = Ex + cos(th);
		Ez = Ez + sin(th);
		break;
	case GLUT_KEY_DOWN:
		Ex = Ex - cos(th);
		Ez = Ez - sin(th);
		break;
	default:
		break;
	}
}

void InitGL(void)
{
	glShadeModel(GL_SMOOTH);							// Enable Smooth Shading
	glClearColor(0.0f, 0.0f, 0.0f, 0.5f);				// Black Background
	glClearDepth(1.0f);									// Depth Buffer Setup
	glEnable(GL_DEPTH_TEST);							// Enables Depth Testing
	glDepthFunc(GL_LEQUAL);								// The Type Of Depth Testing To Do
	glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);	// Really Nice Perspective Calculations
	glNewList(67, GL_COMPILE),
		glPushMatrix();
	glTranslated(0, 1, 0);
	GLUquadricObj* a = gluNewQuadric();
	gluSphere(a, 2, 4, 6);
	glPopMatrix();
	glEndList();
}

void ReSizeGLScene(int w, int h)
{
	glViewport(0, 0, (GLsizei)w, (GLsizei)h);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(45.0f, (GLfloat)w / (GLfloat)h, 0.1f, 100.0f);
	//gluOrtho2D(0, 100, 0, 100);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
}
void DrawGLScene(void)
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glLoadIdentity();
	gluLookAt(Ex, 0, Ez, cos(th) + Ex, 0, sin(th) + Ez, 0, 1, 0);
	GLUquadricObj * a = gluNewQuadric();

	glPushMatrix();
	glColor3ub(130, 143, 139);
	glTranslated(0, -1, 0);
	glScaled(1, 0.1, 1);
	glutSolidCube(10);
	glPopMatrix();

	glPushMatrix();
	glColor3ub(237, 81, 81);
	glRotated(var++, 0, 2, 1);
	for (int i = 0; i < 10; i++) {
		glTranslated(0, 0, 10);
		glCallList(67);
	}
	glPopMatrix();


	glFlush();
}

void Animation(int)
{
	glutPostRedisplay();
	glutTimerFunc(1000 / 60, Animation, 0);
}


int main(int argc, char** argv)
{
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_SINGLE); // Use single display buffer.
	glutInitWindowSize(640, 640);
	glutInitWindowPosition(0, 0);
	glutCreateWindow("EMPTY WINDOW");
	InitGL();
	glutReshapeFunc(ReSizeGLScene);
	glutDisplayFunc(DrawGLScene);
	glutKeyboardFunc(keyboard);
	glutSpecialFunc(Special);
	Animation(0);
	glutMainLoop();
	return 0;
}
