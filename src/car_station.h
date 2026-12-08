#ifndef CAR_STATION_H
#define CAR_STATION_H

#include <memory>
#include <string>
#include "car.h"
#include "dineable.h"
#include "logger.h"
#include "queue.h"
#include "refuelable.h"
#include "stats.h"

class CarStation {
 private:
  std::string stationName;
  std::unique_ptr<Queue<Car>> queue;
  std::unique_ptr<Refuelable> fuel;
  std::unique_ptr<Dineable> dining;
  Logger logger;
  Stats& stats;

 public:
  CarStation(std::string name,
             std::unique_ptr<Queue<Car>> queue,
             std::unique_ptr<Refuelable> fuel,
             std::unique_ptr<Dineable> dining,
             Logger logger,
             Stats& stats);

  const std::string& name() const;
  bool canServe(const Car& car) const;
  bool isFull() const;
  void addCar(const Car& car);
  void serveCars();
};

#endif
