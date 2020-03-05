/*
* CPSC 3710 Spring 2020
* Copyright 2019 Everett Blakley and Logan Wilkie
* Everett Blakley <everett.blakley@uleth.ca>
* Logan Wilkie <logan.wilkie@uleth.ca>
*/

#ifndef IOBJECT_H
#define IOBJECT_H

class IObject
{
public:
  virtual ~IObject() {}

  /**
     * Draws the object
    */
  virtual void draw();
};

#endif // IOBJECT_H