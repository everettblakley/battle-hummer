/*
* CPSC 3710 Spring 2020
* Copyright 2019 Everett Blakley
* Everett Blakley <everett.blakley@uleth.ca>
*/

#ifndef HUMMER_H
#define HUMMER_H

#include "Vector.h"
#include <math.h>
#include <GL/glut.h>

class Hummer
{
public:
  Vector position;
  Vector velocity;
  float angle;
  float movement = 0.2f;
  float rotation = 0.0f;
  float angleDelta = 1.0f;

  Hummer() : position(), velocity(), angle(180) {}
  Hummer(Vector pos) : position(pos), velocity(), angle(180) {}

  void move(int direction)
  {
    if (direction == 1 || direction == -1)
    {
      if (fmod(fabs(angle), 360.0) == 0.0)
      {
        if (direction == 1 && position.z != 140.0)
          position.z += 3.5;
        else if (direction == -1 && position.z != -140.0)
          position.z -= 3.5;
      } 
      else if (fmod(fabs(angle), 180.0) == 0.0) {
        if (direction == 1 && position.z != -140.0)
          position.z -= 3.5;
        else if (direction == -1 && position.z != 140.0)
          position.z += 3.5;
      }
      else if (fmod(fabs(angle), 270.0) == 0.0) {
        if (direction == 1 && position.x != -140.0)
          position.x -= 3.5;
        else if (direction == -1 && position.x != 140.0)
          position.x += 3.5;
      }
      else if (fmod(fabs(angle), 90.0) == 0.0) {
        if (direction == 1 && position.x != 140.0)
          position.x += 3.5;
        else if (direction == -1 && position.x != -140.0)
          position.x -= 3.5;
      }
    }
  }

  void update()
  {
    if (rotation != 0)
    {
      angle += rotation;
      rotation = 0;
      velocity *= 0.0f;
    }
    position += velocity;
    velocity *= 0.95;

    if (!compare(velocity.x, 0.0f) || !compare(velocity.z, 0.0f)) {
      tireAngle += 5;
    }

    outerAntennaRotate += outerAntennaSpeed;
    midAntennaRotate += midAntennaSpeed;
    innerAntennaRotate += innerAntennaSpeed;
    antennaRotate += antennaSpeed;
  }

  void draw();

private:
  float antennaRotate = 0.0;
  float antennaSpeed = 0.80;
  float outerAntennaRotate = 30.0;
  float outerAntennaSpeed = 1.35;
  float midAntennaRotate = 0.0;
  float midAntennaSpeed = 1.55;
  float innerAntennaRotate = 0.0;
  float innerAntennaSpeed = 2.05;
  float tireAngle = 0.0;
};

#endif