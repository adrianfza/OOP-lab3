#include "car_station.h"
#include <utility>

CarStation::CarStation(std::string name,
                       std::unique_ptr<Queue<Car>> queue,
                       std::unique_ptr<Refuelable> fuel,
                       std::unique_ptr<Dineable> dining,
                       Logger logger,
                       Stats& stats)
    : stationName(std::move(name)),
      queue(std::move(queue)),
      fuel(std::move(fuel)),
      dining(std::move(dining)),
      logger(std::move(logger)),
      stats(stats) {}

const std::string& CarStation::name() const {
  return stationName;
}

bool CarStation::canServe(const Car& car) const {
  if (!fuel->accepts(car.type())) {
    return false;
  }
  if (car.isDining()) {
    return dining->accepts(car.passengers());
  }
  return true;
}

bool CarStation::isFull() const {
  return queue->isFull();
}

void CarStation::addCar(const Car& car) {
  queue->enqueue(car);
  logger.trace("Added car " + std::to_string(car.id()) + " to " + stationName);
}

void CarStation::serveCars() {
  int servedCount = 0;
  while (!queue->isEmpty()) {
    Car car = queue->dequeue();
    if (car.isDining()) {
      dining->serveDinner(car);
      ++stats.dining;
    } else {
      ++stats.notDining;
    }

    if (car.passengers() == Passengers::PEOPLE) {
      ++stats.people;
    } else {
      ++stats.robots;
    }

    fuel->refuel(car);
    ++stats.served;
    ++servedCount;
  }

  if (servedCount > 0) {
    logger.info("Station " + stationName + " served " +
                std::to_string(servedCount) + " cars");
  }
}
