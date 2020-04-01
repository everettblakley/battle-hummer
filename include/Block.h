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
#include "Building.h"

float AntennaRotation = 0.0;

enum BuildingType
{
  SQUARE = 1,
  CYLINDER = 2,
  SPHERE = 3
};

void drawBuilding(BuildingType type)
{
   if (type == SQUARE)
      drawSquareBuilding();
   else if (type == CYLINDER)
      drawCylinderBuilding(AntennaRotation);
   else
      drawSphereBuilding(AntennaRotation);
}

    // Draws a square block using the top left and bottom right (x, z) coordinate
void drawBlock(Vector topLeft, Vector bottomRight, float elevation = 1.0) {
  glTranslatef(0.0f, elevation, 0.0f);

  // Top surface
  glColor3f(0.5f, 0.5f, 0.5f);
  glBegin(GL_QUADS);
  glVertex3f(bottomRight.x, 0.0f, bottomRight.z);
  glVertex3f(bottomRight.x, 0.0f, topLeft.z);
  glVertex3f(topLeft.x, 0.0f, topLeft.z);
  glVertex3f(topLeft.x, 0.0f, bottomRight.z);
  glEnd();
  
  glTranslatef(0.0f, -elevation, 0.0f);

  // Front surface
  glColor3f(0.2f, 0.2f, 0.2f);
  glBegin(GL_QUADS);
  glVertex3f(topLeft.x, elevation, bottomRight.z);
  glVertex3f(topLeft.x, 0.0f, bottomRight.z);
  glVertex3f(bottomRight.x, 0.0f, bottomRight.z);
  glVertex3f(bottomRight.x, elevation, bottomRight.z);
  glEnd();

  // Left surface
  glBegin(GL_QUADS);
  glVertex3f(topLeft.x, elevation, topLeft.z);
  glVertex3f(topLeft.x, 0.0f, topLeft.z);
  glVertex3f(topLeft.x, 0.0f, bottomRight.z);
  glVertex3f(topLeft.x, elevation, bottomRight.z);
  glEnd();

  // Back surface
  glBegin(GL_QUADS);
  glVertex3f(bottomRight.x, elevation, topLeft.z);
  glVertex3f(bottomRight.x, 0.0f, topLeft.z);
  glVertex3f(topLeft.x, 0.0f, topLeft.z);
  glVertex3f(topLeft.x, elevation, topLeft.z);
  glEnd();

  // Right surface
  glBegin(GL_QUADS);
  glVertex3f(bottomRight.x, elevation, bottomRight.z);
  glVertex3f(bottomRight.x, 0.0f, bottomRight.z);
  glVertex3f(bottomRight.x, 0.0f, topLeft.z);
  glVertex3f(bottomRight.x, elevation, topLeft.z);
  glEnd();

  AntennaRotation = fmod(AntennaRotation + 0.025, 360.0);

  // for (int i = 0; i < numBuildings; i++) {
    float x_mid = (topLeft.x + bottomRight.x)/2.0f;
    float z_mid = (topLeft.z + bottomRight.z)/2.0f;
    glTranslatef(x_mid, 0.25, z_mid);
    drawCylinderBuilding(AntennaRotation);
  // }
}
#endif // BLOCK_H