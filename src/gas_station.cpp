#include "gas_station.h"
#include <string>
#include <utility>

GasStation::GasStation(Stats& stats, Logger logger)
    : stats(stats), logger(std::move(logger)) {}

bool GasStation::accepts(CarType type) const {
  return type == CarType::GAS;
}

void GasStation::refuel(const Car& car) {
  ++stats.gas;
  stats.consumptionGas += car.consumption();
  logger.trace("Refueling gas car " + std::to_string(car.id()));
}
