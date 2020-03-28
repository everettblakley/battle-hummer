/*
* CPSC 3710 Spring 2020
* Copyright 2019 Everett Blakley
* Everett Blakley <everett.blakley@uleth.ca>
*/

#define PROGRAM_TITLE "Viewing Test"
#define NUMBER_OF_OBJECTS 10
#define PI 3.1415926535897932384626433832795

#include <iostream>
#include <stdlib.h>
#include <stdio.h>
#include <cstdlib>
#include <cmath>
#include <time.h>
#include <GL/gl.h>
#include <GL/glut.h>
#include <GL/glu.h>

#include "Vector.h"
#include "Truck.h"

using namespace std;

static Vector randomPositions[NUMBER_OF_OBJECTS];

int GroundSize = 20;

int WindowWidth = 500;
int WindowHeight = 500;

void drawCube(float scaleX = 1.0, float scaleY = 1.0, float scaleZ = 1.0)
{
  glScalef(scaleX, scaleY, scaleZ);
  glBegin(GL_QUADS);                // Begin drawing the color cube with 6 quads
    // Top face (y = 1.0f)
    // Define vertices in counter-clockwise (CCW) order with normal pointing out
    glColor3f(0.5f, 0.5f, 0.5f);     // Grey
    glVertex3f( 1.0f, 1.0f, -1.0f);
    glVertex3f(-1.0f, 1.0f, -1.0f);
    glVertex3f(-1.0f, 1.0f,  1.0f);
    glVertex3f( 1.0f, 1.0f,  1.0f);

    // Bottom face (y = -1.0f)
    glColor3f(1.0f, 0.5f, 0.0f);     // Orange
    glVertex3f( 1.0f, -1.0f,  1.0f);
    glVertex3f(-1.0f, -1.0f,  1.0f);
    glVertex3f(-1.0f, -1.0f, -1.0f);
    glVertex3f( 1.0f, -1.0f, -1.0f);

    // Front face  (z = 1.0f)
    glColor3f(1.0f, 0.0f, 0.0f);     // Red
    glVertex3f( 1.0f,  1.0f, 1.0f);
    glVertex3f(-1.0f,  1.0f, 1.0f);
    glVertex3f(-1.0f, -1.0f, 1.0f);
    glVertex3f( 1.0f, -1.0f, 1.0f);

    // Back face (z = -1.0f)
    glColor3f(1.0f, 1.0f, 0.0f);     // Yellow
    glVertex3f( 1.0f, -1.0f, -1.0f);
    glVertex3f(-1.0f, -1.0f, -1.0f);
    glVertex3f(-1.0f,  1.0f, -1.0f);
    glVertex3f( 1.0f,  1.0f, -1.0f);

    // Left face (x = -1.0f)
    glColor3f(0.0f, 0.0f, 1.0f);     // Blue
    glVertex3f(-1.0f,  1.0f,  1.0f);
    glVertex3f(-1.0f,  1.0f, -1.0f);
    glVertex3f(-1.0f, -1.0f, -1.0f);
    glVertex3f(-1.0f, -1.0f,  1.0f);

    // Right face (x = 1.0f)
    glColor3f(1.0f, 0.0f, 1.0f);     // Magenta
    glVertex3f(1.0f,  1.0f, -1.0f);
    glVertex3f(1.0f,  1.0f,  1.0f);
    glVertex3f(1.0f, -1.0f,  1.0f);
    glVertex3f(1.0f, -1.0f, -1.0f);
  glEnd();  // End of drawing color-cube
}

void drawPyramid(void)
{
  glBegin(GL_TRIANGLES);           // Begin drawing the pyramid with 4 triangles
    // Front
    glColor3f(1.0f, 0.0f, 0.0f);     // Red
    glVertex3f( 0.0f, 1.0f, 0.0f);
    glColor3f(0.0f, 1.0f, 0.0f);     // Green
    glVertex3f(-1.0f, -1.0f, 1.0f);
    glColor3f(0.0f, 0.0f, 1.0f);     // Blue
    glVertex3f(1.0f, -1.0f, 1.0f);

    // Right
    glColor3f(1.0f, 0.0f, 0.0f);     // Red
    glVertex3f(0.0f, 1.0f, 0.0f);
    glColor3f(0.0f, 0.0f, 1.0f);     // Blue
    glVertex3f(1.0f, -1.0f, 1.0f);
    glColor3f(0.0f, 1.0f, 0.0f);     // Green
    glVertex3f(1.0f, -1.0f, -1.0f);

    // Back
    glColor3f(1.0f, 0.0f, 0.0f);     // Red
    glVertex3f(0.0f, 1.0f, 0.0f);
    glColor3f(0.0f, 1.0f, 0.0f);     // Green
    glVertex3f(1.0f, -1.0f, -1.0f);
    glColor3f(0.0f, 0.0f, 1.0f);     // Blue
    glVertex3f(-1.0f, -1.0f, -1.0f);

    // Left
    glColor3f(1.0f,0.0f,0.0f);       // Red
    glVertex3f( 0.0f, 1.0f, 0.0f);
    glColor3f(0.0f,0.0f,1.0f);       // Blue
    glVertex3f(-1.0f,-1.0f,-1.0f);
    glColor3f(0.0f,1.0f,0.0f);       // Green
    glVertex3f(-1.0f,-1.0f, 1.0f);
  glEnd();   // Done drawing the pyramid
}

void Truck::draw()
{
  drawCube(0.5, 0.5, 1.0);
}

Truck truck = Truck();

static float fieldOfView = 45.0f;
static Vector eyePosition = Vector(0.0, 2.0f, 0.0f);
static Vector lookatPosition = Vector(0.0, 0.0, 100.0);

void setProjection(void)
{
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  gluPerspective(fieldOfView, (GLfloat) WindowWidth / (GLfloat) WindowWidth, 0.1f, 100.0f);
  lookatPosition = Vector(truck.angle) * 100;
  eyePosition = truck.position;
  eyePosition.y = 2.0;

  gluLookAt(eyePosition.x, eyePosition.y, eyePosition.z,
            lookatPosition.x, lookatPosition.y, lookatPosition.z,
            0.0, 1.0, 0.0);
}

void display(void)
{
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();

  glColor4f((99.0/255.0), (247.0/255.0), (99.0/255.0), 0.01f);

  glBegin(GL_QUADS);
    glVertex3i(-GroundSize, 0, -GroundSize);
    glVertex3i(GroundSize, 0, -GroundSize);
    glVertex3i(GroundSize, 0, GroundSize);
    glVertex3i(-GroundSize, 0, GroundSize);
  glEnd();

  glLoadIdentity();
  glTranslatef(truck.position.x, 1.0, truck.position.z);
  glRotatef(truck.angle, 0, 1, 0);
  truck.draw();

  for (int i = 0; i < 5; i++)
  {
    glLoadIdentity();
    glTranslatef(randomPositions[i].x, 1.0f, randomPositions[i].z);
    drawCube();
  }

  for (int i = 5; i < 10; i++)
  {
    glLoadIdentity();
    glTranslatef(randomPositions[i].x, 1.0f, randomPositions[i].z);
    drawPyramid();
  }
 
  glFlush();
  glutSwapBuffers();

  setProjection();
  truck.update();
}

void init(void)
{
  glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // Set background color to black and opaque
  glClearDepth(1.0f);                   // Set background depth to farthest
  glEnable(GL_DEPTH_TEST);   // Enable depth testing for z-culling
  glDepthFunc(GL_LESS);    // Set the type of depth-test
  glShadeModel(GL_SMOOTH);   // Enable smooth shading
  glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);  // Nice perspective corrections

  /* Generate some random coordinates */
  for (int i = 0; i < NUMBER_OF_OBJECTS; i++)
  {
    float randomX = rand() % (GroundSize * 2) - GroundSize + 1;
    float randomZ = rand() % (GroundSize * 2) - GroundSize + 1;
    randomPositions[i] = {randomX, randomZ};
  }
}

void mouseControl(int button, int state, int x, int y)
{
  switch (button)
  {
    case 3:
      if (state == GLUT_DOWN)
      {
        fieldOfView += 1.0f;
      }
      break;
    case 4:
      if (state == GLUT_DOWN)
      {
        fieldOfView -= 1.0f;
      }
      break;
    default:
      printf("Mouse clicked %d %d\n", button, state);
      break;
  }
}

void specialKeyControl(int key, int x, int y)
{
  switch (key)
  {
    case GLUT_KEY_UP:
      truck.move(1);
      break;
    case GLUT_KEY_DOWN:
      truck.move(-1);
      break;
    case GLUT_KEY_LEFT:
      truck.angle -= 90;
      break;
    case GLUT_KEY_RIGHT:
      truck.angle += 90;
      break;
    case GLUT_KEY_F1:
      // if (eyePosition.z < 0)
      // {
      //   eyePosition.z = -eyePosition.z;
      // }
      break;
    case GLUT_KEY_F2:
      // if (eyePosition.z > 0)
      // {
      //   eyePosition.z = -eyePosition.z;
      // }
      break;
    case GLUT_KEY_F3:
      break;
    case GLUT_KEY_F4:
      break;
    case GLUT_KEY_F5:
      break;
    case GLUT_KEY_F6:
      break;
    case GLUT_KEY_F7:
      break;
    case GLUT_KEY_F8:
      break;
    case GLUT_KEY_F9:
      break;
    case GLUT_KEY_F10:
      break;
    case GLUT_KEY_F11:
      break;
    case GLUT_KEY_F12:
      break;
    default:
      printf("Special key pressed: %d\n", key);
      break;
  }
}

void keyboardControl(unsigned char key, int x, int y)
{
  switch (key)
  {
  default:
    printf("Key pressed: %d\n", key);
    break;
  }
}

void reshape(int w, int h)
{
  if (h == 0)
  {
    h = 1;
  }

  /* Set the view port */
  glViewport(0, 0, w, h);

  WindowWidth = w;
  WindowHeight = h;

  setProjection();
}

int main(int argc, char **argv)
{

  glutInit(&argc, argv);
  int initial_width = glutGet(GLUT_WINDOW_WIDTH) | WindowWidth;
  int initial_height = glutGet(GLUT_WINDOW_HEIGHT) | WindowHeight;

  glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB | GLUT_DEPTH);
  glutInitWindowSize(initial_width, initial_height);
  glutInitWindowPosition(200, 200);
  glutCreateWindow(PROGRAM_TITLE);

  init();
  glutReshapeFunc(reshape);
  glutDisplayFunc(display);
  glutIdleFunc(display);

  glutMouseFunc(&mouseControl);
  glutSpecialFunc(&specialKeyControl);
  glutKeyboardFunc(&keyboardControl);

  glutMainLoop();
  return 0; /* We'll never be here.*/
}
