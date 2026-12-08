#include "car.h"

Car::Car(int id, CarType type, Passengers passengers, bool isDining, int consumption)
    : carId(id),
      carType(type),
      carPassengers(passengers),
      dining(isDining),
      fuelConsumption(consumption) {}

int Car::id() const {
  return carId;
}

CarType Car::type() const {
  return carType;
}

Passengers Car::passengers() const {
  return carPassengers;
}

bool Car::isDining() const {
  return dining;
}

int Car::consumption() const {
  return fuelConsumption;
}
