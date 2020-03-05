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

using namespace std;

float z_offset = 5.0;
float eye[3] = {0.0, 0.0, z_offset};
float look_at = 0.0;

void display(void)
{
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();

  gluLookAt(0, 5, 5,
            0, 0, 0,
            0, 1, 0);

  glColor3i(255, 255, 0);

  // Ground surface
  glBegin(GL_QUADS);
  glVertex3i(-100, 0, -100);
  glVertex3i(-100, 0, 100);
  glVertex3i(100, 0, 100);
  glVertex3i(100, 0, -100);
  glEnd();

  drawStreets();

  glMatrixMode(GL_PROJECTION);

  glFlush();
}

void init(void)
{
  /* select clearing color 	*/
  glClearColor(0.0, 0.0, 0.0, 0.0);
  glShadeModel(GL_FLAT);
}

void mouseControl(int button, int state, int x, int y)
{
  switch (button)
  {
  default:
    printf("Mouse clicked %d", button);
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

  /* Set the view port */
  glViewport(0, 0, w, h);

  /* Projection transformation */
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  glFrustum(-10.0, 10.0, /* Left and right boundary */
            -10.0, 10.0, /* bottom and top boundary */
            1.5, 20.0);  /* near and far boundary */

  glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char **argv)
{

  glutInit(&argc, argv);
  int initial_width = glutGet(GLUT_WINDOW_WIDTH) | 500;
  int initial_height = glutGet(GLUT_WINDOW_HEIGHT) | 500;

  glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
  glutInitWindowSize(initial_width, initial_height);
  glutInitWindowPosition(200, 200);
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
