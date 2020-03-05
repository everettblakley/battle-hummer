#include <GL/gl.h>
#include <GL/glut.h>
#include <GL/glu.h>
#include <iostream>
#include "Streets.h"

void drawStreets()
{
  // glPushMatrix();

  glBegin(GL_QUADS);
  glColor3f(255, 0, 0);
  glVertex3i(0.5f, 0.0f, 0.0f);
  glVertex3i(0.5f, 0.0f, -5.0f);
  glVertex3i(-0.5f, 0.0f, -5.0f);
  glVertex3i(-0.5f, 0.0f, 0.0f);
  glEnd();

  // glPopMatrix();
}