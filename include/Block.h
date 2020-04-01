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
void drawBlock(Vector topLeft, Vector bottomRight);

#endif // BLOCK_H