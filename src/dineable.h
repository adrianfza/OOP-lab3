#ifndef DINEABLE_H
#define DINEABLE_H

#include "car.h"

class Dineable {
 public:
  virtual ~Dineable() = default;
  virtual bool accepts(Passengers passengers) const = 0;
  virtual void serveDinner(const Car& car) = 0;
};

#endif
