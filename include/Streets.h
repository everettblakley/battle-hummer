/*
* CPSC 3710 Spring 2020
* Copyright 2019 Everett Blakley and Logan Wilkie
* Everett Blakley <everett.blakley@uleth.ca>
* Logan Wilkie <logan.wilkie@uleth.ca>
*/

#ifndef STREETS_H
#define STREETS_H

#include <GL/gl.h>
#include <GL/glut.h>
#include <GL/glu.h>
#include <vector>

void drawStreets(float scaleX, float scaleZ, int countX, int countZ = -1, float streetWidth = -1)
{
  if (countZ == -1) countZ = countX;

  // Default street width is 1/4 of the distance between consectutive streets
  // We take the max of X and Z for this distance, arbitrarily
  if (streetWidth == -1)
  {
    int count = countX > countZ ? countX : countZ;
    streetWidth = (float)(1.0f/((count-1)*4));
  }
  glScalef(scaleX, 0.0, scaleZ);


  glColor3f(0.5f, 0.5f, 0.5f);
  for (int i = 0; i < countX; i++)
  {
    glBegin(GL_QUADS);
      glVertex3f((float)i/(countX - 1) + streetWidth, 0.0f, 0.0f - streetWidth);
      glVertex3f((float)i/(countX - 1) - streetWidth, 0.0f, 0.0f - streetWidth);
      glVertex3f((float)i/(countX - 1) - streetWidth, 0.0f, 1.0f + streetWidth);
      glVertex3f((float)i/(countX - 1) + streetWidth, 0.0f, 1.0f + streetWidth);
    glEnd();
  }

  for (int j = 0; j < countZ; j++)
  {
    glBegin(GL_QUADS);
      glVertex3f(1.0f + streetWidth, 0.0f, (float)j/(countZ - 1) + streetWidth);
      glVertex3f(1.0f + streetWidth, 0.0f, (float)j/(countZ - 1) - streetWidth);
      glVertex3f(0.0f - streetWidth, 0.0f, (float)j/(countZ - 1) - streetWidth);
      glVertex3f(0.0f - streetWidth, 0.0f, (float)j/(countZ - 1) + streetWidth);
    glEnd();
  }

  glColor3f((247.0f/255.0f), (181.0f/255.0f), 0);
  glPushAttrib(GL_ENABLE_BIT);
  glLineStipple(4, 0xAAAA);
  glEnable(GL_LINE_STIPPLE);
  for (int i = 0; i < countX; i++)
  {
    glBegin(GL_LINES);
      glVertex3f((float)i/(countX - 1), 0.0f, 0.0f);
      glVertex3f((float)i/(countX - 1), 0.0f, 1.0f);
    glEnd();
  }

  for (int j = 0; j < countZ; j++)
  {
    glBegin(GL_LINES);
      glVertex3f(0.0f, 0.0f, (float)j/(countZ - 1));
      glVertex3f(1.0f, 0.0f, (float)j/(countZ - 1));
    glEnd();
  }
  glPopAttrib();
}

// Draws streets between each pair of (x,z) coords
void drawStreets(std::vector<float> xCoords, std::vector<float> zCoords, float streetWidth = -1)
{
  glPushAttrib(GL_ENABLE_BIT);
  glLineStipple(4, 0xBBBB);
  glEnable(GL_LINE_STIPPLE);
  for (unsigned int i = 0; i < xCoords.size(); i++)
  {
    for (unsigned int j = 0; j < zCoords.size(); j++)
    {
      // if (streetWidth > 0.0f)
      // {
      //   glColor3f(0.2f, 0.2f, 0.2f);
      //   glBegin(GL_QUADS);
      //   glVertex3f(xCoords[i] + streetWidth/2, 0.0f, zCoords[j]   - streetWidth/2);
      //   glVertex3f(xCoords[i] - streetWidth/2, 0.0f, zCoords[j]   - streetWidth/2);
      //   glVertex3f(xCoords[i] - streetWidth/2, 0.0f, zCoords[j+1] + streetWidth/2);
      //   glVertex3f(xCoords[i] + streetWidth/2, 0.0f, zCoords[j+1] + streetWidth/2);
      //   glEnd();

      //   glBegin(GL_QUADS);
      //   glVertex3f(xCoords[i+1] + streetWidth/2, 0.0f, zCoords[j] + streetWidth/2);
      //   glVertex3f(xCoords[i+1] + streetWidth/2, 0.0f, zCoords[j] - streetWidth/2);
      //   glVertex3f(xCoords[i]   - streetWidth/2, 0.0f, zCoords[j] - streetWidth/2);
      //   glVertex3f(xCoords[i]   - streetWidth/2, 0.0f, zCoords[j] + streetWidth/2);
      //   glEnd();

      // }

      glColor3f((247.0f/255.0f), (181.0f/255.0f), 0);
      glBegin(GL_LINES);  
      glVertex3f(xCoords[i], 0.5f, zCoords[j]);
      glVertex3f(xCoords[i+1], 0.5f, zCoords[j]);
      glEnd();

      glBegin(GL_LINES);  
      glVertex3f(xCoords[i], 0.0f, zCoords[j]);
      glVertex3f(xCoords[i], 0.0f, zCoords[j+1]);
      glEnd();      
    }
  }

  glPopAttrib();
}

#endif // STREETS_H