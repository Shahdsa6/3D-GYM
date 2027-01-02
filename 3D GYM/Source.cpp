// 3D Gym - OpenGL + GLU + freeglut
#include <GL/freeglut.h>
#include <cmath>
#include <cctype>

const float PI = 3.14159265f;
float camX = 0, camY = 3, camZ = 28, yaw = 0, pitch = -5;   // camera
float T = 0;                                                // animation time
float doorOpen = 0;                                         // 0 closed, 1 open
bool paused = false, keys[256] = { false }, special[256] = { false };
int lastX = 0, lastY = 0, lastMs = 0;

// ---------------- Basic shapes ----------------
void color(float r, float g, float b) { glColor3f(r, g, b); }

void ball(float x, float y, float z, float r) {
	glPushMatrix();
	glTranslatef(x, y, z);
	glutSolidSphere(r, 20, 16);
	glPopMatrix();
}

// Text in the XY plane, centred on (x,y)
void text3D(const char* s, float x, float y, float z, float height) {
	float k = height / 119.0f;
	glPushMatrix();
	glTranslatef(x - glutStrokeLength(GLUT_STROKE_ROMAN, (const unsigned char*)s) * k / 2, y, z);
	glScalef(k, k, k);
	glLineWidth(4);
	for (; *s; s++) glutStrokeCharacter(GLUT_STROKE_ROMAN, *s);
	glLineWidth(1);
	glPopMatrix();
}

// ---------------- Building ----------------
void building() {
	// grass
	color(0.35f, 0.55f, 0.3f);
	glPushMatrix();
	glTranslatef(0, -0.3f + 0.2f / 2, 0);
	glScalef(100, 0.2f, 100);
	glutSolidCube(1);
	glPopMatrix();
	// path
	color(0.55f, 0.55f, 0.55f);
	glPushMatrix();
	glTranslatef(0, -0.1f + 0.08f / 2, 22);
	glScalef(5, 0.08f, 14);
	glutSolidCube(1);
	glPopMatrix();
	// gym floor
	color(0.72f, 0.68f, 0.62f);
	glPushMatrix();
	glTranslatef(0, -0.1f + 0.1f / 2, 0);
	glScalef(40, 0.1f, 30);
	glutSolidCube(1);
	glPopMatrix();
	color(0.85f, 0.82f, 0.76f);
	// back wall
	glPushMatrix();
	glTranslatef(0, 5 / 2, -15);
	glScalef(40, 5, 0.3f);
	glutSolidCube(1);
	glPopMatrix();
	// side walls
	glPushMatrix();
	glTranslatef(-20, 5 / 2, 0);
	glScalef(0.3f, 5, 30);
	glutSolidCube(1);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(20, 5 / 2, 0);
	glScalef(0.3f, 5, 30);
	glutSolidCube(1);
	glPopMatrix();
	// front wall
	glPushMatrix();
	glTranslatef(-11, 5 / 2, 15);
	glScalef(18, 5, 0.3f);
	glutSolidCube(1);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(11, 5 / 2, 15);
	glScalef(18, 5, 0.3f);
	glutSolidCube(1);
	glPopMatrix();
	// above the door
	glPushMatrix();
	glTranslatef(0, 3.5f + 1.5f / 2, 15);
	glScalef(4, 1.5f, 0.3f);
	glutSolidCube(1);
	glPopMatrix();
	color(0.3f, 0.3f, 0.35f);                                        // beams for fans
	glPushMatrix();
	glTranslatef(0, 5 + 0.2f / 2, -3);
	glScalef(40, 0.2f, 0.3f);
	glutSolidCube(1);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(0, 5 + 0.2f / 2, 6);
	glScalef(40, 0.2f, 0.3f);
	glutSolidCube(1);
	glPopMatrix();
	// automatic sliding door
	for (int s = -1; s <= 1; s += 2) {
		float x = s * (1.0f + doorOpen * 1.9f);
		color(0.45f, 0.7f, 0.85f);
		glPushMatrix();
		glTranslatef(x, 3.5f / 2, 15.2f);
		glScalef(1.96f, 3.5f, 0.08f);
		glutSolidCube(1);
		glPopMatrix();
		color(0.2f, 0.2f, 0.2f);
		glPushMatrix();
		glTranslatef(x - s * 0.8f, 1.3f + 0.8f / 2, 15.3f);
		glScalef(0.08f, 0.8f, 0.08f);
		glutSolidCube(1);
		glPopMatrix();
	}
}

// ---------------- Outside ----------------
void outside() {
	// sign
	color(0.1f, 0.15f, 0.35f);
	glPushMatrix();
	glTranslatef(0, 5 + 1.8f / 2, 15.1f);
	glScalef(9, 1.8f, 0.3f);
	glutSolidCube(1);
	glPopMatrix();
	glDisable(GL_LIGHTING);
	color(1, 0.8f, 0.1f);      text3D("POWER GYM", 0, 5.45f, 15.3f, 0.9f);
	glEnable(GL_LIGHTING);
	for (int s = -1; s <= 1; s += 2) {
		for (int i = 0; i < 2; i++) {                                // lampposts
			float x = s * 3.5f, z = 18 + i * 7;
			color(0.15f, 0.15f, 0.15f);
			glPushMatrix();
			glTranslatef(x, 0, z);
			glRotatef(atan2f(-(3.5f), 0) * 180 / PI, 1, 0, 0);
			glutSolidCylinder(0.1f, hypotf(3.5f, 0), 16, 1);
			glPopMatrix();
			color(1, 0.95f, 0.6f);      ball(x, 3.7f, z, 0.3f);
		}
		for (int i = 0; i < 3; i++) {                                // trees
			float x = s * (9 + i * 6), z = 20 + (i % 2) * 4;
			color(0.45f, 0.28f, 0.12f);
			glPushMatrix();
			glTranslatef(x, 0, z);
			glRotatef(atan2f(-(2), 0) * 180 / PI, 1, 0, 0);
			glutSolidCylinder(0.3f, hypotf(2, 0), 16, 1);
			glPopMatrix();
			color(0.15f, 0.5f, 0.18f);
			ball(x, 2.8f, z, 1.3f); ball(x, 3.9f, z, 0.9f);
		}
		color(0.55f, 0.33f, 0.15f);                                  // benches
		glPushMatrix();
		glTranslatef(s * 6, 0.5f + 0.12f / 2, 18);
		glScalef(2.4f, 0.12f, 0.7f);
		glutSolidCube(1);
		glPopMatrix();
		glPushMatrix();
		glTranslatef(s * 6, 0.8f + 0.6f / 2, 17.65f);
		glScalef(2.4f, 0.6f, 0.1f);
		glutSolidCube(1);
		glPopMatrix();
		color(0.2f, 0.2f, 0.2f);
		glPushMatrix();
		glTranslatef(s * 6 - 1, 0.5f / 2, 18);
		glScalef(0.12f, 0.5f, 0.6f);
		glutSolidCube(1);
		glPopMatrix();
		glPushMatrix();
		glTranslatef(s * 6 + 1, 0.5f / 2, 18);
		glScalef(0.12f, 0.5f, 0.6f);
		glutSolidCube(1);
		glPopMatrix();
	}
}

// ---------------- Reception ----------------
void chair(float x, float z, float angle) {
	glPushMatrix();
	glTranslatef(x, 0, z); glRotatef(angle, 0, 1, 0);
	color(0.2f, 0.2f, 0.25f);
	glPushMatrix();
	glTranslatef(0, 0.5f + 0.12f / 2, 0);
	glScalef(0.7f, 0.12f, 0.7f);
	glutSolidCube(1);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(0, 0.6f + 0.8f / 2, -0.3f);
	glScalef(0.7f, 0.8f, 0.1f);
	glutSolidCube(1);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(0, 0, 0);
	glRotatef(atan2f(-(0.5f), 0) * 180 / PI, 1, 0, 0);
	glutSolidCylinder(0.08f, hypotf(0.5f, 0), 16, 1);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(0, 0.06f / 2, 0);
	glScalef(0.6f, 0.06f, 0.6f);
	glutSolidCube(1);
	glPopMatrix();
	glPopMatrix();
}

void reception() {
	// counter
	color(0.45f, 0.27f, 0.14f);
	glPushMatrix();
	glTranslatef(7, 1.1f / 2, 10);
	glScalef(4, 1.1f, 1);
	glutSolidCube(1);
	glPopMatrix();
	color(0.9f, 0.9f, 0.9f);
	glPushMatrix();
	glTranslatef(7, 1.1f + 0.1f / 2, 10);
	glScalef(4.3f, 0.1f, 1.2f);
	glutSolidCube(1);
	glPopMatrix();
	color(0.1f, 0.1f, 0.1f);                                         // computer
	glPushMatrix();
	glTranslatef(6.3f, 1.2f + 0.05f / 2, 10);
	glScalef(0.4f, 0.05f, 0.3f);
	glutSolidCube(1);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(6.3f, 1.2f + 0.3f / 2, 10);
	glScalef(0.08f, 0.3f, 0.08f);
	glutSolidCube(1);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(6.3f, 1.45f + 0.6f / 2, 10);
	glScalef(0.9f, 0.6f, 0.08f);
	glutSolidCube(1);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(6.3f, 1.2f + 0.04f / 2, 9.65f);
	glScalef(0.7f, 0.04f, 0.25f);
	glutSolidCube(1);
	glPopMatrix();
	color(0.3f, 0.6f, 0.9f);
	glPushMatrix();
	glTranslatef(6.3f, 1.5f + 0.5f / 2, 9.95f);
	glScalef(0.8f, 0.5f, 0.02f);
	glutSolidCube(1);
	glPopMatrix();
	chair(6.3f, 8.8f, 0);
	color(0.6f, 0.15f, 0.15f);                                       // sofa
	glPushMatrix();
	glTranslatef(-6, 0.55f / 2, 13.8f);
	glScalef(3.6f, 0.55f, 1.2f);
	glutSolidCube(1);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(-6, 0.55f + 0.8f / 2, 14.3f);
	glScalef(3.6f, 0.8f, 0.25f);
	glutSolidCube(1);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(-7.9f, 0.9f / 2, 13.8f);
	glScalef(0.25f, 0.9f, 1.2f);
	glutSolidCube(1);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(-4.1f, 0.9f / 2, 13.8f);
	glScalef(0.25f, 0.9f, 1.2f);
	glutSolidCube(1);
	glPopMatrix();
	color(0.4f, 0.25f, 0.1f);                                        // coffee table
	glPushMatrix();
	glTranslatef(-6, 0.45f + 0.1f / 2, 12);
	glScalef(1.8f, 0.1f, 0.9f);
	glutSolidCube(1);
	glPopMatrix();
	for (int i = -1; i <= 1; i += 2)
		for (int j = -1; j <= 1; j += 2) {
			glPushMatrix();
			glTranslatef(-6 + i * 0.75f, 0.45f / 2, 12 + j * 0.3f);
			glScalef(0.1f, 0.45f, 0.1f);
			glutSolidCube(1);
			glPopMatrix();
		}
	// water cooler
	color(0.95f, 0.95f, 0.95f);
	glPushMatrix();
	glTranslatef(-3, 1.3f / 2, 14.3f);
	glScalef(0.7f, 1.3f, 0.7f);
	glutSolidCube(1);
	glPopMatrix();
	color(0.3f, 0.6f, 1);
	glPushMatrix();
	glTranslatef(-3, 1.3f, 14.3f);
	glRotatef(atan2f(-(2 - 1.3f), 0) * 180 / PI, 1, 0, 0);
	glutSolidCylinder(0.3f, hypotf(2 - 1.3f, 0), 16, 1);
	glPopMatrix();
}

// ---------------- Cardio ----------------
void treadmill(float x, float z) {
	glPushMatrix();
	glTranslatef(x, 0, z);
	color(0.25f, 0.25f, 0.28f);
	glPushMatrix();
	glTranslatef(0, 0.3f / 2, 0);
	glScalef(1.4f, 0.3f, 3);
	glutSolidCube(1);
	glPopMatrix();
	color(0.05f, 0.05f, 0.05f);
	glPushMatrix();
	glTranslatef(0, 0.3f + 0.04f / 2, 0);
	glScalef(1.0f, 0.04f, 2.8f);
	glutSolidCube(1);
	glPopMatrix();
	color(0.6f, 0.6f, 0.6f);                                         // moving belt stripes
	float off = fmodf(T * 1.5f, 0.4f);
	for (int i = 0; i < 7; i++) {
		glPushMatrix();
		glTranslatef(0, 0.34f + 0.01f / 2, -1.35f + i * 0.4f + off);
		glScalef(1.0f, 0.01f, 0.08f);
		glutSolidCube(1);
		glPopMatrix();
	}
	for (int s = -1; s <= 1; s += 2) {
		glPushMatrix();
		glTranslatef(s * 0.6f, 0.3f, -1.3f);
		glRotatef(atan2f(-(1.6f - 0.3f), -1.4f + 1.3f) * 180 / PI, 1, 0, 0);
		glutSolidCylinder(0.06f, hypotf(1.6f - 0.3f, -1.4f + 1.3f), 16, 1);
		glPopMatrix();
		glPushMatrix();
		glTranslatef(s * 0.6f, 1.4f, -1.38f);
		glRotatef(atan2f(-(1.3f - 1.4f), -0.4f + 1.38f) * 180 / PI, 1, 0, 0);
		glutSolidCylinder(0.05f, hypotf(1.3f - 1.4f, -0.4f + 1.38f), 16, 1);
		glPopMatrix();
	}
	color(0.1f, 0.1f, 0.12f);
	glPushMatrix();
	glTranslatef(0, 1.5f + 0.5f / 2, -1.4f);
	glScalef(1.4f, 0.5f, 0.15f);
	glutSolidCube(1);
	glPopMatrix();
	glPopMatrix();
}

void bike(float x, float z) {
	glPushMatrix();
	glTranslatef(x, 0, z);
	color(0.2f, 0.2f, 0.2f);
	glPushMatrix();
	glTranslatef(0, 0.12f / 2, -0.9f);
	glScalef(1, 0.12f, 0.2f);
	glutSolidCube(1);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(0, 0.12f / 2, 0.8f);
	glScalef(1, 0.12f, 0.2f);
	glutSolidCube(1);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(0, 0.05f + 0.1f / 2, -0.05f);
	glScalef(0.15f, 0.1f, 1.7f);
	glutSolidCube(1);
	glPopMatrix();
	color(0.8f, 0.1f, 0.1f);
	// front post
	glPushMatrix();
	glTranslatef(0, 0.1f, -0.9f);
	glRotatef(atan2f(-(1.7f - 0.1f), -0.7f + 0.9f) * 180 / PI, 1, 0, 0);
	glutSolidCylinder(0.08f, hypotf(1.7f - 0.1f, -0.7f + 0.9f), 16, 1);
	glPopMatrix();
	// seat post
	glPushMatrix();
	glTranslatef(0, 0.1f, 0.5f);
	glRotatef(atan2f(-(1.2f - 0.1f), 0.7f - 0.5f) * 180 / PI, 1, 0, 0);
	glutSolidCylinder(0.08f, hypotf(1.2f - 0.1f, 0.7f - 0.5f), 16, 1);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(0, 0.7f, 0.1f);
	glRotatef(atan2f(-(0), -0.8f - 0.1f) * 180 / PI, 1, 0, 0);
	glutSolidCylinder(0.07f, hypotf(0, -0.8f - 0.1f), 16, 1);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(0, 0.7f, 0.1f);
	glRotatef(atan2f(-(1.0f - 0.7f), 0.65f - 0.1f) * 180 / PI, 1, 0, 0);
	glutSolidCylinder(0.07f, hypotf(1.0f - 0.7f, 0.65f - 0.1f), 16, 1);
	glPopMatrix();
	color(0.05f, 0.05f, 0.05f);
	// seat
	glPushMatrix();
	glTranslatef(0, 1.2f + 0.12f / 2, 0.72f);
	glScalef(0.35f, 0.12f, 0.55f);
	glutSolidCube(1);
	glPopMatrix();
	// handlebar
	glPushMatrix();
	glTranslatef(-0.45f, 1.7f, -0.7f);
	glRotatef(atan2f(0, 0.45f + 0.45f) * 180 / PI, 0, 0, 1);
	glRotatef(90, 0, 1, 0);
	glutSolidCylinder(0.05f, hypotf(0.45f + 0.45f, 0), 16, 1);
	glPopMatrix();
	glPushMatrix();                                                  // flywheel
	glTranslatef(0, 0.6f, -0.65f);
	glRotatef(-T * 360, 1, 0, 0);
	glRotatef(90, 0, 1, 0);
	glutSolidTorus(0.06, 0.45, 12, 32);
	color(0.75f, 0.75f, 0.75f);
	for (int i = 0; i < 4; i++) {
		float a = i * PI / 4;
		glPushMatrix();
		glTranslatef(cosf(a) * 0.45f, sinf(a) * 0.45f, 0);
		glRotatef(atan2f((-sinf(a) * 0.45f) - (sinf(a) * 0.45f), (-cosf(a) * 0.45f) - (cosf(a) * 0.45f)) * 180 / PI, 0, 0, 1);
		glRotatef(90, 0, 1, 0);
		glutSolidCylinder(0.025f, hypotf((-cosf(a) * 0.45f) - (cosf(a) * 0.45f), (-sinf(a) * 0.45f) - (sinf(a) * 0.45f)), 16, 1);
		glPopMatrix();
	}
	glPopMatrix();
	for (int s = -1; s <= 1; s += 2) {                               // cranks + pedals
		float a = -T * 4 + (s > 0 ? 0 : PI);
		float py = 0.6f + 0.3f * sinf(a), pz = 0.1f + 0.3f * cosf(a);
		color(0.7f, 0.7f, 0.7f);
		glPushMatrix();
		glTranslatef(s * 0.15f, 0.6f, 0.1f);
		glRotatef(atan2f(-(py - 0.6f), pz - 0.1f) * 180 / PI, 1, 0, 0);
		glutSolidCylinder(0.04f, hypotf(py - 0.6f, pz - 0.1f), 16, 1);
		glPopMatrix();
		color(0.05f, 0.05f, 0.05f);
		glPushMatrix();
		glTranslatef(s * 0.3f, py - 0.04f + 0.08f / 2, pz);
		glScalef(0.3f, 0.08f, 0.18f);
		glutSolidCube(1);
		glPopMatrix();
	}
	glPopMatrix();
}

void tv(float x, int n) {
	color(0.05f, 0.05f, 0.05f);
	glPushMatrix();
	glTranslatef(x, 2.6f + 1.9f / 2, -14.75f);
	glScalef(3.4f, 1.9f, 0.15f);
	glutSolidCube(1);
	glPopMatrix();
	glDisable(GL_LIGHTING);
	color(0.1f, 0.3f, 0.5f);
	glPushMatrix();
	glTranslatef(x, 2.7f + 1.7f / 2, -14.65f);
	glScalef(3.2f, 1.7f, 0.02f);
	glutSolidCube(1);
	glPopMatrix();
	for (int i = 0; i < 8; i++) {                                    // animated bars
		float h = 0.3f + 0.5f * fabsf(sinf(T * 2 + i * 0.7f + n));
		color(0.2f + i * 0.1f, 0.9f - i * 0.08f, 0.6f);
		glPushMatrix();
		glTranslatef(x - 1.3f + i * 0.37f, 2.85f + h / 2, -14.62f);
		glScalef(0.22f, h, 0.02f);
		glutSolidCube(1);
		glPopMatrix();
	}
	color(1, 1, 1); text3D(n == 1 ? "CARDIO" : "KEEP GOING", x, 4.0f, -14.6f, 0.25f);
	glEnable(GL_LIGHTING);
}

void cardio() {
	for (int i = 0; i < 3; i++) {
		treadmill(-17 + i * 2.5f, -11);
		bike(-9.5f + i * 2.0f, -11);
	}
	tv(-14.5f, 1); tv(-7.5f, 2);
}

// ---------------- Weights ----------------
void barbell(float x, float y, float z) {
	color(0.75f, 0.75f, 0.78f);
	glPushMatrix();
	glTranslatef(x - 1.4f, y, z);
	glRotatef(atan2f(0, (x + 1.4f) - (x - 1.4f)) * 180 / PI, 0, 0, 1);
	glRotatef(90, 0, 1, 0);
	glutSolidCylinder(0.05f, hypotf((x + 1.4f) - (x - 1.4f), 0), 16, 1);
	glPopMatrix();
	color(0.08f, 0.08f, 0.08f);
	for (int s = -1; s <= 1; s += 2) {
		glPushMatrix();
		glTranslatef(x + s * 1.0f, y, z);
		glRotatef(atan2f(0, (x + s * 1.2f) - (x + s * 1.0f)) * 180 / PI, 0, 0, 1);
		glRotatef(90, 0, 1, 0);
		glutSolidCylinder(0.4f, hypotf((x + s * 1.2f) - (x + s * 1.0f), 0), 16, 1);
		glPopMatrix();
	}
}

void bench(float x, float z) {
	color(0.7f, 0.1f, 0.1f);
	glPushMatrix();
	glTranslatef(x, 0.6f + 0.18f / 2, z);
	glScalef(0.7f, 0.18f, 2.2f);
	glutSolidCube(1);
	glPopMatrix();
	color(0.2f, 0.2f, 0.2f);
	glPushMatrix();
	glTranslatef(x, 0.6f / 2, z - 0.8f);
	glScalef(0.5f, 0.6f, 0.12f);
	glutSolidCube(1);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(x, 0.6f / 2, z + 0.8f);
	glScalef(0.5f, 0.6f, 0.12f);
	glutSolidCube(1);
	glPopMatrix();
	for (int s = -1; s <= 1; s += 2) {
		glPushMatrix();
		glTranslatef(x + s * 0.65f, 0, z - 0.9f);
		glRotatef(atan2f(-(1.55f), 0) * 180 / PI, 1, 0, 0);
		glutSolidCylinder(0.07f, hypotf(1.55f, 0), 16, 1);
		glPopMatrix();
	}
	barbell(x, 1.6f, z - 0.9f);
}

void weights() {
	// rubber floor
	color(0.18f, 0.18f, 0.2f);
	glPushMatrix();
	glTranslatef(11.5f, 0.02f / 2, -8);
	glScalef(15, 0.02f, 12);
	glutSolidCube(1);
	glPopMatrix();
	bench(6.5f, -8); bench(10, -8);
	barbell(8, 0.42f, -4);                                           // barbell on floor
	color(0.25f, 0.25f, 0.28f);                                      // dumbbell rack
	glPushMatrix();
	glTranslatef(15, 0.6f + 0.1f / 2, -14);
	glScalef(6, 0.1f, 0.8f);
	glutSolidCube(1);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(15, 1.3f + 0.1f / 2, -14);
	glScalef(6, 0.1f, 0.8f);
	glutSolidCube(1);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(12, 1.4f / 2, -14);
	glScalef(0.15f, 1.4f, 0.8f);
	glutSolidCube(1);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(18, 1.4f / 2, -14);
	glScalef(0.15f, 1.4f, 0.8f);
	glutSolidCube(1);
	glPopMatrix();
	for (int row = 0; row < 2; row++)
		for (int i = 0; i < 6; i++) {
			float x = 12.6f + i * 0.95f, y = 0.9f + row * 0.7f, r = 0.14f + i * 0.012f;
			color(0.75f, 0.75f, 0.75f);
			glPushMatrix();
			glTranslatef(x, y, -14.3f);
			glRotatef(atan2f(-(0), -13.7f + 14.3f) * 180 / PI, 1, 0, 0);
			glutSolidCylinder(0.04f, hypotf(0, -13.7f + 14.3f), 16, 1);
			glPopMatrix();
			color(0.05f, 0.05f, 0.05f);
			glPushMatrix();
			glTranslatef(x, y, -14.35f);
			glRotatef(atan2f(-(0), -14.15f + 14.35f) * 180 / PI, 1, 0, 0);
			glutSolidCylinder(r, hypotf(0, -14.15f + 14.35f), 16, 1);
			glPopMatrix();
			glPushMatrix();
			glTranslatef(x, y, -13.85f);
			glRotatef(atan2f(-(0), -13.65f + 13.85f) * 180 / PI, 1, 0, 0);
			glutSolidCylinder(r, hypotf(0, -13.65f + 13.85f), 16, 1);
			glPopMatrix();
		}
	// cable machine: handle goes down exactly as far as the stack goes up
	float lift = 0.6f * (1 - cosf(T * 2));
	color(0.8f, 0.8f, 0.82f);
	glPushMatrix();
	glTranslatef(17, 0, -7);
	glRotatef(atan2f(-(4), 0) * 180 / PI, 1, 0, 0);
	glutSolidCylinder(0.1f, hypotf(4, 0), 16, 1);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(17, 0, -5);
	glRotatef(atan2f(-(4), 0) * 180 / PI, 1, 0, 0);
	glutSolidCylinder(0.1f, hypotf(4, 0), 16, 1);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(17, 4, -7);
	glRotatef(atan2f(-(0), -5 + 7) * 180 / PI, 1, 0, 0);
	glutSolidCylinder(0.1f, hypotf(0, -5 + 7), 16, 1);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(17, 4, -6);
	glRotatef(atan2f(0, 14.8f - 17) * 180 / PI, 0, 0, 1);
	glRotatef(90, 0, 1, 0);
	glutSolidCylinder(0.1f, hypotf(14.8f - 17, 0), 16, 1);
	glPopMatrix();
	color(0.1f, 0.1f, 0.1f);
	for (int i = 0; i < 8; i++) {
		glPushMatrix();
		glTranslatef(17, 0.2f + lift + i * 0.17f + 0.15f / 2, -6);
		glScalef(0.6f, 0.15f, 1.2f);
		glutSolidCube(1);
		glPopMatrix();
	}
	ball(17, 3.85f, -6, 0.15f); ball(15, 3.85f, -6, 0.15f);          // pulleys
	color(0.02f, 0.02f, 0.02f);
	glPushMatrix();
	glTranslatef(17, 1.55f + lift, -6);
	glRotatef(atan2f(-(3.85f - (1.55f + lift)), 0) * 180 / PI, 1, 0, 0);
	glutSolidCylinder(0.02f, hypotf(3.85f - (1.55f + lift), 0), 16, 1);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(17, 3.98f, -6);
	glRotatef(atan2f(0, 15 - 17) * 180 / PI, 0, 0, 1);
	glRotatef(90, 0, 1, 0);
	glutSolidCylinder(0.02f, hypotf(15 - 17, 0), 16, 1);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(15, 3.85f, -6);
	glRotatef(atan2f(-((2.9f - lift) - 3.85f), 0) * 180 / PI, 1, 0, 0);
	glutSolidCylinder(0.02f, hypotf((2.9f - lift) - 3.85f, 0), 16, 1);
	glPopMatrix();
	color(0.9f, 0.7f, 0.1f);
	// pull handle
	glPushMatrix();
	glTranslatef(15, 2.9f - lift, -6.5f);
	glRotatef(atan2f(-(0), -5.5f + 6.5f) * 180 / PI, 1, 0, 0);
	glutSolidCylinder(0.06f, hypotf(0, -5.5f + 6.5f), 16, 1);
	glPopMatrix();
	color(0.7f, 0.1f, 0.1f);
	glPushMatrix();
	glTranslatef(14.5f, 0.5f + 0.15f / 2, -6);
	glScalef(0.8f, 0.15f, 0.8f);
	glutSolidCube(1);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(14.5f, 0, -6);
	glRotatef(atan2f(-(0.5f), 0) * 180 / PI, 1, 0, 0);
	glutSolidCylinder(0.1f, hypotf(0.5f, 0), 16, 1);
	glPopMatrix();
}

// ---------------- Stretching ----------------
void stretching() {
	float mats[3][3] = { {0.2f, 0.4f, 0.8f}, {0.5f, 0.2f, 0.6f}, {0.1f, 0.6f, 0.5f} };
	for (int i = 0; i < 3; i++) {
		glColor3fv(mats[i]);
		glPushMatrix();
		glTranslatef(-15, 0.08f / 2, 2 + i * 3.0f);
		glScalef(4, 0.08f, 1.6f);
		glutSolidCube(1);
		glPopMatrix();
		ball(-11, 0.6f, 2 + i * 3.0f, 0.6f);
	}
	// mirror frame
	color(0.35f, 0.2f, 0.1f);
	glPushMatrix();
	glTranslatef(-19.8f, 0.3f + 3.7f / 2, 5);
	glScalef(0.1f, 3.7f, 10);
	glutSolidCube(1);
	glPopMatrix();
	color(0.7f, 0.85f, 0.92f);
	glPushMatrix();
	glTranslatef(-19.73f, 0.45f + 3.4f / 2, 5);
	glScalef(0.04f, 3.4f, 9.7f);
	glutSolidCube(1);
	glPopMatrix();
	color(0.95f, 0.98f, 1);                                             // glare lines
	for (int i = 0; i < 3; i++) {
		glPushMatrix();
		glTranslatef(-19.7f, 1.0f, 1.5f + i * 3);
		glRotatef(atan2f(-(3.3f - 1.0f), (2.8f + i * 3) - (1.5f + i * 3)) * 180 / PI, 1, 0, 0);
		glutSolidCylinder(0.03f, hypotf(3.3f - 1.0f, (2.8f + i * 3) - (1.5f + i * 3)), 16, 1);
		glPopMatrix();
	}
}

// ---------------- Boxing (bonus) ----------------
void boxing() {
	// ring platform
	color(0.15f, 0.25f, 0.6f);
	glPushMatrix();
	glTranslatef(0, 0.5f / 2, -9);
	glScalef(6.4f, 0.5f, 6.4f);
	glutSolidCube(1);
	glPopMatrix();
	color(0.9f, 0.9f, 0.9f);
	glPushMatrix();
	glTranslatef(0, 0.5f + 0.03f / 2, -9);
	glScalef(6, 0.03f, 6);
	glutSolidCube(1);
	glPopMatrix();
	for (int s = -1; s <= 1; s += 2)
		for (int t = -1; t <= 1; t += 2) {
			color(t > 0 ? 0.8f : 0.1f, 0.1f, t > 0 ? 0.1f : 0.8f);
			glPushMatrix();
			glTranslatef(s * 3, 0.5f, -9 + t * 3);
			glRotatef(atan2f(-(2.3f - 0.5f), 0) * 180 / PI, 1, 0, 0);
			glutSolidCylinder(0.12f, hypotf(2.3f - 0.5f, 0), 16, 1);
			glPopMatrix();
		}
	for (int i = 0; i < 3; i++) {                                    // ropes
		float y = 1.0f + i * 0.5f;
		color(0.85f, 0.1f, 0.1f);
		glPushMatrix();
		glTranslatef(-3, y, -12);
		glRotatef(atan2f(0, 3 + 3) * 180 / PI, 0, 0, 1);
		glRotatef(90, 0, 1, 0);
		glutSolidCylinder(0.04f, hypotf(3 + 3, 0), 16, 1);
		glPopMatrix();
		glPushMatrix();
		glTranslatef(-3, y, -6);
		glRotatef(atan2f(0, 3 + 3) * 180 / PI, 0, 0, 1);
		glRotatef(90, 0, 1, 0);
		glutSolidCylinder(0.04f, hypotf(3 + 3, 0), 16, 1);
		glPopMatrix();
		glPushMatrix();
		glTranslatef(-3, y, -12);
		glRotatef(atan2f(-(0), -6 + 12) * 180 / PI, 1, 0, 0);
		glutSolidCylinder(0.04f, hypotf(0, -6 + 12), 16, 1);
		glPopMatrix();
		glPushMatrix();
		glTranslatef(3, y, -12);
		glRotatef(atan2f(-(0), -6 + 12) * 180 / PI, 1, 0, 0);
		glutSolidCylinder(0.04f, hypotf(0, -6 + 12), 16, 1);
		glPopMatrix();
	}
	// swinging punching bag, pivot on the ceiling beam
	glPushMatrix();
	glTranslatef(0, 5, -3);
	glRotatef(20 * sinf(T * 2.5f), 0, 0, 1);
	color(0.6f, 0.6f, 0.6f);
	glPushMatrix();
	glTranslatef(0, 0, 0);
	glRotatef(atan2f(-(-1.8f), 0) * 180 / PI, 1, 0, 0);
	glutSolidCylinder(0.03f, hypotf(-1.8f, 0), 16, 1);
	glPopMatrix();
	color(0.7f, 0.08f, 0.05f);
	glPushMatrix();
	glTranslatef(0, -1.8f, 0);
	glRotatef(atan2f(-(-3.8f + 1.8f), 0) * 180 / PI, 1, 0, 0);
	glutSolidCylinder(0.5f, hypotf(-3.8f + 1.8f, 0), 16, 1);
	glPopMatrix();
	glPopMatrix();
}

// ---------------- Locker room (bonus) ----------------
void lockerRoom() {
	color(0.75f, 0.78f, 0.8f);                                       // partitions
	glPushMatrix();
	glTranslatef(13, 3.5f / 2, 5.5f);
	glScalef(0.2f, 3.5f, 3);
	glutSolidCube(1);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(13, 3.5f / 2, 12.5f);
	glScalef(0.2f, 3.5f, 5);
	glutSolidCube(1);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(16.5f, 3.5f / 2, 4);
	glScalef(7, 3.5f, 0.2f);
	glutSolidCube(1);
	glPopMatrix();
	for (int i = 0; i < 6; i++) {                                    // lockers
		float x = 13.8f + i * 0.8f;
		color(0.2f, 0.45f, 0.55f);
		glPushMatrix();
		glTranslatef(x, 2.6f / 2, 4.5f);
		glScalef(0.75f, 2.6f, 0.7f);
		glutSolidCube(1);
		glPopMatrix();
		color(0.9f, 0.9f, 0.9f);
		glPushMatrix();
		glTranslatef(x + 0.22f, 1.3f + 0.3f / 2, 4.87f);
		glScalef(0.06f, 0.3f, 0.04f);
		glutSolidCube(1);
		glPopMatrix();
	}
	color(0.55f, 0.33f, 0.15f);
	glPushMatrix();
	glTranslatef(16, 0.5f + 0.12f / 2, 7);
	glScalef(3.5f, 0.12f, 0.7f);
	glutSolidCube(1);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(14.6f, 0.5f / 2, 7);
	glScalef(0.15f, 0.5f, 0.6f);
	glutSolidCube(1);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(17.4f, 0.5f / 2, 7);
	glScalef(0.15f, 0.5f, 0.6f);
	glutSolidCube(1);
	glPopMatrix();
	for (int i = 0; i < 2; i++) {                                    // sinks + mirrors
		float z = 8 + i * 1.8f;
		color(1, 1, 1);
		glPushMatrix();
		glTranslatef(19.4f, 1 + 0.25f / 2, z);
		glScalef(0.9f, 0.25f, 1);
		glutSolidCube(1);
		glPopMatrix();
		color(0.6f, 0.6f, 0.65f);
		glPushMatrix();
		glTranslatef(19.7f, 1.25f, z);
		glRotatef(atan2f(-(1.55f - 1.25f), 0) * 180 / PI, 1, 0, 0);
		glutSolidCylinder(0.05f, hypotf(1.55f - 1.25f, 0), 16, 1);
		glPopMatrix();
		glPushMatrix();
		glTranslatef(19.7f, 1.55f, z);
		glRotatef(atan2f(0, 19.35f - 19.7f) * 180 / PI, 0, 0, 1);
		glRotatef(90, 0, 1, 0);
		glutSolidCylinder(0.05f, hypotf(19.35f - 19.7f, 0), 16, 1);
		glPopMatrix();
		color(0.7f, 0.85f, 0.92f);
		glPushMatrix();
		glTranslatef(19.8f, 1.8f + 1.2f / 2, z);
		glScalef(0.05f, 1.2f, 1);
		glutSolidCube(1);
		glPopMatrix();
	}
	// shower stall
	color(0.6f, 0.75f, 0.8f);
	glPushMatrix();
	glTranslatef(17, 2.8f / 2, 13.5f);
	glScalef(0.1f, 2.8f, 3);
	glutSolidCube(1);
	glPopMatrix();
	color(0.6f, 0.6f, 0.65f);
	glPushMatrix();
	glTranslatef(19.8f, 3, 13.5f);
	glRotatef(atan2f(0, 19 - 19.8f) * 180 / PI, 0, 0, 1);
	glRotatef(90, 0, 1, 0);
	glutSolidCylinder(0.05f, hypotf(19 - 19.8f, 0), 16, 1);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(19, 3, 13.5f);
	glRotatef(atan2f(-(2.85f - 3), 0) * 180 / PI, 1, 0, 0);
	glutSolidCylinder(0.2f, hypotf(2.85f - 3, 0), 16, 1);
	glPopMatrix();
}

void fan(float x, float z) {
	color(0.2f, 0.2f, 0.2f);
	glPushMatrix();
	glTranslatef(x, 5, z);
	glRotatef(atan2f(-(4.4f - 5), 0) * 180 / PI, 1, 0, 0);
	glutSolidCylinder(0.06f, hypotf(4.4f - 5, 0), 16, 1);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(x, 4.35f, z);
	glRotatef(T * 250, 0, 1, 0);
	ball(0, 0, 0, 0.25f);
	color(0.5f, 0.3f, 0.15f);
	for (int i = 0; i < 4; i++) {
		glRotatef(90, 0, 1, 0);
		glPushMatrix();
		glTranslatef(1.1f, 0.05f / 2, 0);
		glScalef(1.8f, 0.05f, 0.4f);
		glutSolidCube(1);
		glPopMatrix();
	}
	glPopMatrix();
}

// ---------------- HUD, camera, input ----------------
void hud() {
	const char* s = "WASD move | Q/E down/up | Arrows or mouse drag look | 1-7 views | P pause | Esc quit";
	glDisable(GL_LIGHTING); glDisable(GL_DEPTH_TEST);
	glMatrixMode(GL_PROJECTION); glPushMatrix(); glLoadIdentity();
	gluOrtho2D(0, glutGet(GLUT_WINDOW_WIDTH), 0, glutGet(GLUT_WINDOW_HEIGHT));
	glMatrixMode(GL_MODELVIEW); glPushMatrix(); glLoadIdentity();
	color(0, 0, 0);
	glRasterPos2i(12, 14);
	glutBitmapString(GLUT_BITMAP_HELVETICA_18, (const unsigned char*)s);
	glPopMatrix();
	glMatrixMode(GL_PROJECTION); glPopMatrix();
	glMatrixMode(GL_MODELVIEW);
	glEnable(GL_LIGHTING); glEnable(GL_DEPTH_TEST);
}

void display() {
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glLoadIdentity();
	glRotatef(-pitch, 1, 0, 0);
	glRotatef(yaw, 0, 1, 0);
	glTranslatef(-camX, -camY, -camZ);
	float sun[] = { 0.4f, 1, 0.6f, 0 }, lamp[] = { 0, 4.5f, 0, 1 };
	glLightfv(GL_LIGHT0, GL_POSITION, sun);
	glLightfv(GL_LIGHT1, GL_POSITION, lamp);
	building(); outside(); reception(); cardio(); weights();
	stretching(); boxing(); lockerRoom();
	fan(-10, -3); fan(10, -3); fan(-6, 6); fan(6, 6);
	hud();
	glutSwapBuffers();
}

void reshape(int w, int h) {
	if (h == 0) h = 1;
	glViewport(0, 0, w, h);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(60, (double)w / h, 0.1, 200);
	glMatrixMode(GL_MODELVIEW);
}

void setView(int n) {   // entrance, reception, cardio, weights, stretch, boxing, lockers
	float v[7][5] = { {0, 3, 28, 0, -5}, {0, 3.5f, 4, 160, -15}, {-11, 4, -2, -10, -18},
					 {8, 4, 1, 25, -18}, {-7, 4, 9, -75, -20}, {5, 4, 0, -30, -18},
					 {14, 4.5f, 12.5f, 30, -30} };
	camX = v[n][0]; camY = v[n][1]; camZ = v[n][2]; yaw = v[n][3]; pitch = v[n][4];
}

void keyDown(unsigned char k, int, int) {
	if (k == 27) glutLeaveMainLoop();
	if (k == 'p' || k == 'P') paused = !paused;
	if (k >= '1' && k <= '7') setView(k - '1');
	keys[tolower(k)] = true;
}
void keyUp(unsigned char k, int, int) { keys[tolower(k)] = false; }
void specialDown(int k, int, int) { if (k < 256) special[k] = true; }
void specialUp(int k, int, int) { if (k < 256) special[k] = false; }
void mouse(int, int, int x, int y) { lastX = x; lastY = y; }
void motion(int x, int y) {
	yaw += (x - lastX) * 0.3f;
	pitch -= (y - lastY) * 0.3f;
	pitch = fmaxf(-89, fminf(89, pitch));
	lastX = x; lastY = y;
}

void update(int) {
	int now = glutGet(GLUT_ELAPSED_TIME);
	float dt = (now - lastMs) / 1000.0f;
	lastMs = now;
	if (!paused) T += dt;

	float move = 8 * dt, turn = 90 * dt, a = yaw * PI / 180;
	float fx = sinf(a), fz = -cosf(a);                  // forward direction
	if (keys['w']) { camX += fx * move; camZ += fz * move; }
	if (keys['s']) { camX -= fx * move; camZ -= fz * move; }
	if (keys['d']) { camX -= fz * move; camZ += fx * move; }
	if (keys['a']) { camX += fz * move; camZ -= fx * move; }
	if (keys['e']) camY += move;
	if (keys['q']) camY = fmaxf(0.5f, camY - move);
	if (special[GLUT_KEY_LEFT])  yaw -= turn;
	if (special[GLUT_KEY_RIGHT]) yaw += turn;
	if (special[GLUT_KEY_UP])    pitch = fminf(89, pitch + turn);
	if (special[GLUT_KEY_DOWN])  pitch = fmaxf(-89, pitch - turn);

	// door opens when the camera is near it
	bool isNear = fabsf(camX) < 4 && fabsf(camZ - 15) < 6;
	doorOpen = fmaxf(0, fminf(1, doorOpen + (isNear ? dt : -dt)));

	glutPostRedisplay();
	glutTimerFunc(16, update, 0);
}

void init() {
	glClearColor(0.55f, 0.75f, 0.95f, 1);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);
	glEnable(GL_LIGHT1);
	glEnable(GL_COLOR_MATERIAL);
	glEnable(GL_NORMALIZE);          // keeps lighting correct after glScalef
	float amb[] = { 0.3f, 0.3f, 0.3f, 1 }, sun[] = { 0.6f, 0.6f, 0.6f, 1 };
	float lamp[] = { 0.3f, 0.3f, 0.25f, 1 };
	glLightModelfv(GL_LIGHT_MODEL_AMBIENT, amb);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, sun);
	glLightfv(GL_LIGHT1, GL_DIFFUSE, lamp);
}

int main(int argc, char** argv) {
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
	glutInitWindowSize(1200, 750);
	glutCreateWindow("3D Gym");
	init();
	glutDisplayFunc(display);
	glutReshapeFunc(reshape);
	glutKeyboardFunc(keyDown);
	glutKeyboardUpFunc(keyUp);
	glutSpecialFunc(specialDown);
	glutSpecialUpFunc(specialUp);
	glutMouseFunc(mouse);
	glutMotionFunc(motion);
	glutIgnoreKeyRepeat(1);
	lastMs = glutGet(GLUT_ELAPSED_TIME);
	glutTimerFunc(16, update, 0);
	glutMainLoop();
	return 0;
}