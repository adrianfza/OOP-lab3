#ifndef DISPATCHER_H
#define DISPATCHER_H

#include <memory>
#include <vector>
#include "car.h"
#include "car_station.h"
#include "logger.h"

class Dispatcher {
 private:
  std::vector<std::unique_ptr<CarStation>> stations;
  int serveEvery;
  int pendingCars = 0;
  Logger logger;

  void serveAll();

 public:
  Dispatcher(std::vector<std::unique_ptr<CarStation>> stations,
             int serveEvery,
             Logger logger);

  void dispatch(const Car& car);
  void finish();
};

#endif
