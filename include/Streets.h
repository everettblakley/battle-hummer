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
#include <iostream>

void drawStreets(float scaleX, float scaleZ, int countX, int countZ = -1, float streetWidth = -1);

#endif // STREETS_H