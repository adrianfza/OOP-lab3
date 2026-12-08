#ifndef LINES_CAR_READER_H
#define LINES_CAR_READER_H

#include <string>
#include <vector>
#include "car_reader.h"
#include "logger.h"

class LinesCarReader : public CarReader {
 private:
  std::string filePath;
  Logger logger;

  Car parseLine(const std::string& line, int lineNumber) const;

 public:
  LinesCarReader(std::string filePath, Logger logger);
  std::vector<Car> readAll(Stats& stats) override;
};

#endif
