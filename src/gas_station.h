#ifndef GAS_STATION_H
#define GAS_STATION_H

#include "logger.h"
#include "refuelable.h"
#include "stats.h"

class GasStation : public Refuelable {
 private:
  Stats& stats;
  Logger logger;

 public:
  GasStation(Stats& stats, Logger logger);
  bool accepts(CarType type) const override;
  void refuel(const Car& car) override;
};

#endif
