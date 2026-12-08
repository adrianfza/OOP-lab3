#include "electric_station.h"
#include <string>
#include <utility>

ElectricStation::ElectricStation(Stats& stats, Logger logger)
    : stats(stats), logger(std::move(logger)) {}

bool ElectricStation::accepts(CarType type) const {
  return type == CarType::ELECTRIC;
}

void ElectricStation::refuel(const Car& car) {
  ++stats.electric;
  stats.consumptionElectric += car.consumption();
  logger.trace("Refueling electric car " + std::to_string(car.id()));
}
