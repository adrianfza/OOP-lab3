#ifndef CAR_H
#define CAR_H

enum class CarType {
  ELECTRIC,
  GAS
};

enum class Passengers {
  PEOPLE,
  ROBOTS
};

class Car {
 private:
  int carId;
  CarType carType;
  Passengers carPassengers;
  bool dining;
  int fuelConsumption;

 public:
  Car(int id, CarType type, Passengers passengers, bool isDining, int consumption);

  int id() const;
  CarType type() const;
  Passengers passengers() const;
  bool isDining() const;
  int consumption() const;
};

#endif
