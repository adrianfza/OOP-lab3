#include "dispatcher.h"
#include <utility>
#include "exceptions.h"

Dispatcher::Dispatcher(std::vector<std::unique_ptr<CarStation>> stations,
                       int serveEvery,
                       Logger logger)
    : stations(std::move(stations)),
      serveEvery(serveEvery > 0 ? serveEvery : 5),
      logger(std::move(logger)) {}

void Dispatcher::serveAll() {
  for (const auto& station : stations) {
    station->serveCars();
  }
}

void Dispatcher::dispatch(const Car& car) {
  for (const auto& station : stations) {
    if (!station->canServe(car)) {
      continue;
    }
    if (station->isFull()) {
      logger.warn("Station " + station->name() + " is full for car " +
                  std::to_string(car.id()) + ", trying next");
      continue;
    }
    station->addCar(car);
    ++pendingCars;
    if (pendingCars >= serveEvery) {
      serveAll();
      pendingCars = 0;
    }
    return;
  }

  throw NoStationException("No station for car " + std::to_string(car.id()));
}

void Dispatcher::finish() {
  serveAll();
  pendingCars = 0;
}
