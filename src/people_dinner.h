#ifndef PEOPLE_DINNER_H
#define PEOPLE_DINNER_H

#include "dineable.h"
#include "logger.h"
#include "stats.h"

class PeopleDinner : public Dineable {
 private:
  Stats& stats;
  Logger logger;

 public:
  PeopleDinner(Stats& stats, Logger logger);
  bool accepts(Passengers passengers) const override;
  void serveDinner(const Car& car) override;
};

#endif
