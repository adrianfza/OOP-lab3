#include "people_dinner.h"
#include <string>
#include <utility>

PeopleDinner::PeopleDinner(Stats& stats, Logger logger)
    : stats(stats), logger(std::move(logger)) {}

bool PeopleDinner::accepts(Passengers passengers) const {
  return passengers == Passengers::PEOPLE;
}

void PeopleDinner::serveDinner(const Car& car) {
  ++stats.diningPeople;
  logger.trace("Serving dinner to people in car " + std::to_string(car.id()));
}
