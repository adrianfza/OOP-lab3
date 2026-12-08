#ifndef REFUELABLE_H
#define REFUELABLE_H

#include "car.h"

class Refuelable {
 public:
  virtual ~Refuelable() = default;
  virtual bool accepts(CarType type) const = 0;
  virtual void refuel(const Car& car) = 0;
};

#endif
