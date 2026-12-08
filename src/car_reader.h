#ifndef CAR_READER_H
#define CAR_READER_H

#include <vector>
#include "car.h"
#include "stats.h"

class CarReader {
 public:
  virtual ~CarReader() = default;
  virtual std::vector<Car> readAll(Stats& stats) = 0;
};

#endif
