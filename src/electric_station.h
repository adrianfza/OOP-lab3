#ifndef ELECTRIC_STATION_H
#define ELECTRIC_STATION_H

#include "logger.h"
#include "refuelable.h"
#include "stats.h"

class ElectricStation : public Refuelable {
 private:
  Stats& stats;
  Logger logger;

 public:
  ElectricStation(Stats& stats, Logger logger);
  bool accepts(CarType type) const override;
  void refuel(const Car& car) override;
};

#endif
