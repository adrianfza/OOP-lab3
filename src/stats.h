#ifndef STATS_H
#define STATS_H

#include <string>

struct Stats {
  int total = 0;
  int rejected = 0;
  int served = 0;
  int unserved = 0;
  int electric = 0;
  int gas = 0;
  int people = 0;
  int robots = 0;
  int dining = 0;
  int notDining = 0;
  int diningPeople = 0;
  int diningRobots = 0;
  int consumptionElectric = 0;
  int consumptionGas = 0;

  std::string toJsonString() const;
};

#endif
