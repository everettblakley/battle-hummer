/*
* CPSC 3710 Spring 2020
* Copyright 2019 Everett Blakley
* Everett Blakley <everett.blakley@uleth.ca>
*/

#define PROGRAM_TITLE "Streets Test"

#include <iostream>
#include <stdlib.h>
#include <stdio.h>
#include <GL/gl.h>
#include <GL/glut.h>
#include <GL/glu.h>

#include "Streets.h"
#include "Vector.h"

using namespace std;

static float fieldOfView = 45.0f;
static Vector eye = Vector(0.0, 5.0, 0.0);
static Vector lookat = Vector();

int WindowWidth = 1000;
int WindowHeight = 1000;

int GroundSize = 20;

vector<float> xCoords = {-20.0f, -10.0f, 0.0f, 10.0f, 20.0f};
vector<float> zCoords = {-20.0f, -10.0f, 0.0f, 20.0f};

void setProjection(void)
{
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  gluPerspective(fieldOfView, (GLfloat)WindowWidth / (GLfloat)WindowWidth, 0.1f, 100.0f);

  gluLookAt(eye.x, eye.y, eye.z,
            eye.x, -5.0f, eye.z-50,
            0.0, 1.0, 0.0);
}

void display(void)
{
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();

  glColor4f(0.1, 0.1, 0.1, 0.5);

  glBegin(GL_QUADS);
  glVertex3i(-GroundSize, 0, GroundSize);
  glVertex3i(GroundSize, 0, GroundSize);
  glVertex3i(GroundSize, 0, -GroundSize);
  glVertex3i(-GroundSize, 0, -GroundSize);
  glEnd();

  // glTranslatef(-15.0f, 0.0f, -15.0f);
  // drawStreets(2 * 15, 2 * 15, 5, 8);

  glLoadIdentity();
  drawStreets(xCoords, zCoords, 2);

  glFlush();
  glutSwapBuffers();

  setProjection();
}

void init(void)
{
  glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
  glClearDepth(1.0f);
  glEnable(GL_DEPTH_TEST);
  glDepthFunc(GL_LESS);
  glShadeModel(GL_SMOOTH);
  glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  glEnable(GL_BLEND);
  glEnable(GL_CULL_FACE);
  glCullFace(GL_BACK);
}

void mouseControl(int button, int state, int x, int y)
{
  switch (button)
  {
    case 3:
      if (state == GLUT_DOWN)
      {
        fieldOfView += 5.0f;
        printf("%f\n", fieldOfView);
      }
      break;
    case 4:
      if (state == GLUT_DOWN)
      {
        fieldOfView -= 5.0f;
        printf("%f\n", fieldOfView);
      }
      break;
  default:
    printf("Mouse clicked %d\n", button);
    break;
  }
}

void specialKeyControl(int key, int x, int y)
{
  float change = 5.0f;
  switch (key)
  {
  case GLUT_KEY_UP:
    eye.z += change;
    glutPostRedisplay();
    break;
  case GLUT_KEY_DOWN:
    eye.z -= change;
    glutPostRedisplay();
    break;
  case GLUT_KEY_LEFT:
    eye.x -= change;
    glutPostRedisplay();
    break;
  case GLUT_KEY_RIGHT:
    eye.x += change;
    glutPostRedisplay();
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

  setProjection();
}

int main(int argc, char **argv)
{

  glutInit(&argc, argv);
  int initial_width = glutGet(GLUT_WINDOW_WIDTH) | WindowWidth;
  int initial_height = glutGet(GLUT_WINDOW_HEIGHT) | WindowHeight;

  glutInitDisplayMode(GLUT_SINGLE | GLUT_RGBA);
  glutInitWindowSize(initial_width, initial_height);
  glutCreateWindow(PROGRAM_TITLE);

  init();
  glutDisplayFunc(display);
  glutIdleFunc(display);
  glutReshapeFunc(reshape);

  glutMouseFunc(&mouseControl);
  glutSpecialFunc(&specialKeyControl);
  glutKeyboardFunc(&keyboardControl);

  glutMainLoop();
  return 0; /* We'll never be here.*/
}
