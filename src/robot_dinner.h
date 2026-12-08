#ifndef ROBOT_DINNER_H
#define ROBOT_DINNER_H

#include "dineable.h"
#include "logger.h"
#include "stats.h"

class RobotDinner : public Dineable {
 private:
  Stats& stats;
  Logger logger;

 public:
  RobotDinner(Stats& stats, Logger logger);
  bool accepts(Passengers passengers) const override;
  void serveDinner(const Car& car) override;
};

#endif
