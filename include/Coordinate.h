/*
* CPSC 3710 Spring 2020
* Copyright 2019 Everett Blakley and Logan Wilkie
* Everett Blakley <everett.blakley@uleth.ca>
* Logan Wilkie <logan.wilkie@uleth.ca>
*/

#ifndef COORDINATE_H
#define COORDINATE_H

struct Coordinate
{
  float x;
  float y;
  float z;
  Coordinate() {};
  Coordinate(float _x, float _y , float _z) : x(_x), y(_y), z(_z) {}
  Coordinate(float _x, float _z) : x(_x), z(_z), y(1.0f) {}
};

#endif