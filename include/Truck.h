#ifndef TRUCK_H
#define TRUCK_H

#include "Vector.h"

struct Truck
{
  Vector position;
  Vector velocity;
  float angle;
  float movement = 0.1f;
  
  Truck() : position(), velocity(), angle(0) {}
  Truck(Vector pos) : position(pos), velocity(),  angle(0) {}

  void move(int direction)
  {
    if (direction == 1 || direction == -1)
    {
      Vector acceleration = Vector(angle) * ((float)direction * movement);
      velocity += acceleration;
    }
  }

  void update()
  {
    position += velocity;
    velocity *= 0.95;
  }

  virtual void draw();
};

#endif