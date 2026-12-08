#ifndef NO_DINING_H
#define NO_DINING_H

#include "dineable.h"

class NoDining : public Dineable {
 public:
  bool accepts(Passengers passengers) const override;
  void serveDinner(const Car& car) override;
};

#endif
