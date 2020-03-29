/*
* CPSC 3710 Spring 2020
* Copyright 2019 Everett Blakley
* Everett Blakley <everett.blakley@uleth.ca>
*/

#define PROGRAM_TITLE "Cybertruck in the City"
#define NUMBER_OF_OBJECTS 10

#include <stdlib.h>
#include <stdio.h>
#include <cstdlib>
#include <cmath>
#include <time.h>
#include <GL/gl.h>
#include <GL/glut.h>
#include <GL/glu.h>

#include "Utils.h"
#include "Vector.h"

using namespace std;

int WindowWidth = 1200;
int WindowHeight = 1000;

static float fieldOfView = 45.0f;
static Vector eyePosition;
static Vector lookatPosition;

bool displayDebugInformation = false;

void setProjection(void)
{
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  gluPerspective(fieldOfView, (GLfloat)WindowWidth / (GLfloat)WindowWidth, 0.1f, 100.0f);

  gluLookAt(eyePosition.x, eyePosition.y, eyePosition.z,
            lookatPosition.x, lookatPosition.y, lookatPosition.z,
            0.0, 1.0, 0.0);
}

void drawDebugInformation(void)
{
  if (!displayDebugInformation)
  {
    return;
  }
  glLoadIdentity();
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
}

void display(void)
{
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();
}

void init(void)
{
  glClearColor(0.0f, 0.0f, 0.0f, 1.0f);              
  glClearDepth(1.0f);                                
  glEnable(GL_DEPTH_TEST);                           
  glDepthFunc(GL_LESS);                              
  glShadeModel(GL_SMOOTH);                           
  // glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST); 
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  glEnable(GL_BLEND);
}

void mouseControl(int button, int state, int x, int y)
{
  switch (button)
  {
  default:
    printf("Mouse clicked %d %d\n", button, state);
    break;
  }
}

void specialKeyControl(int key, int x, int y)
{
  switch (key)
  {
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

  glutInitDisplayMode(GLUT_SINGLE | GLUT_RGBA | GLUT_DEPTH);
  glutInitWindowSize(initial_width, initial_height);
  glutCreateWindow(PROGRAM_TITLE);

  init();
  glutReshapeFunc(reshape);
  glutDisplayFunc(display);
  glutIdleFunc(display);

  // glutMouseFunc(&mouseControl);
  // glutSpecialFunc(&specialKeyControl);
  // glutKeyboardFunc(&keyboardControl);

  glutMainLoop();
  return 0; /* We'll never be here.*/
}
