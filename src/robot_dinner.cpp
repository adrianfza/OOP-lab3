#include "robot_dinner.h"
#include <string>
#include <utility>

RobotDinner::RobotDinner(Stats& stats, Logger logger)
    : stats(stats), logger(std::move(logger)) {}

bool RobotDinner::accepts(Passengers passengers) const {
  return passengers == Passengers::ROBOTS;
}

void RobotDinner::serveDinner(const Car& car) {
  ++stats.diningRobots;
  logger.trace("Serving dinner to robots in car " + std::to_string(car.id()));
}
