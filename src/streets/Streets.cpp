#include "Streets.h"

// Draws steets from (0, 0) to (1, 1);
void drawStreets(float scaleX, float scaleZ, int countX, int countZ, float streetWidth)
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