/*
* CPSC 3710 Spring 2020
* Copyright 2019 Everett Blakley
* Everett Blakley <everett.blakley@uleth.ca>
*/

#ifndef BLOCK_H
#define BLOCK_H

#include <GL/gl.h>
#include <GL/glut.h>
#include <GL/glu.h>
#include <cstdlib>
#include <vector>

#include "Vector.h"
#include "Utils.h"

// Draws a square block using the top left and bottom right (x, z) coordinate
void drawBlock(Vector topLeft, Vector bottomRight)
{
  glColor3f(0.5f, 0.5f, 0.5f);
  glBegin(GL_QUADS);
  glVertex3f(bottomRight.x, 0.0f, bottomRight.z);
  glVertex3f(bottomRight.x, 0.0f, topLeft.z);
  glVertex3f(topLeft.x, 0.0f, topLeft.z);
  glVertex3f(topLeft.x, 0.0f, bottomRight.z);
  glEnd();

  int buildings = rand() % 4 + 1;
  for (int i = 0; i < buildings; i++)
  {
    float x_diff = topLeft.x - bottomRight.x;
    float z_diff = topLeft.z - bottomRight.z;
    float x = rand() % (int)x_diff + topLeft.x;
    float z = rand() % (int)z_diff + topLeft.z;
    glLoadIdentity();
    glRotatef(180, 0.0, 0.0, 1.0);
    glTranslatef(topLeft.x - x_diff/2.0f, 0.0,topLeft.x - z_diff/2.0f);
    drawCube();
  }
}

#endif // BLOCK_H