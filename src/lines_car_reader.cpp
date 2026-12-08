#include "lines_car_reader.h"

#include <fstream>
#include <sstream>
#include <utility>
#include "exceptions.h"

LinesCarReader::LinesCarReader(std::string filePath, Logger logger)
    : filePath(std::move(filePath)), logger(std::move(logger)) {}

Car LinesCarReader::parseLine(const std::string& line, int lineNumber) const {
  std::istringstream iss(line);
  std::vector<std::string> tokens;
  std::string token;
  while (iss >> token) {
    tokens.push_back(token);
  }

  if (tokens.size() != 5) {
    throw InvalidCarException("line " + std::to_string(lineNumber) +
                              ": expected 5 fields, got " +
                              std::to_string(tokens.size()));
  }

  int id = 0;
  try {
    std::size_t pos = 0;
    id = std::stoi(tokens[0], &pos);
    if (pos != tokens[0].size()) {
      throw InvalidCarException("line " + std::to_string(lineNumber) +
                                ": invalid id '" + tokens[0] + "'");
    }
  } catch (const InvalidCarException&) {
    throw;
  } catch (const std::exception&) {
    throw InvalidCarException("line " + std::to_string(lineNumber) +
                              ": invalid id '" + tokens[0] + "'");
  }

  CarType type;
  if (tokens[1] == "ELECTRIC") {
    type = CarType::ELECTRIC;
  } else if (tokens[1] == "GAS") {
    type = CarType::GAS;
  } else {
    throw InvalidCarException("car " + std::to_string(id) +
                              ": unknown type " + tokens[1]);
  }

  Passengers passengers;
  if (tokens[2] == "PEOPLE") {
    passengers = Passengers::PEOPLE;
  } else if (tokens[2] == "ROBOTS") {
    passengers = Passengers::ROBOTS;
  } else {
    throw InvalidCarException("car " + std::to_string(id) +
                              ": invalid passengers " + tokens[2]);
  }

  bool isDining = false;
  if (tokens[3] == "true") {
    isDining = true;
  } else if (tokens[3] == "false") {
    isDining = false;
  } else {
    throw InvalidCarException("car " + std::to_string(id) +
                              ": invalid dining flag " + tokens[3]);
  }

  int consumption = 0;
  try {
    std::size_t pos = 0;
    consumption = std::stoi(tokens[4], &pos);
    if (pos != tokens[4].size()) {
      throw InvalidCarException("car " + std::to_string(id) +
                                ": consumption is not a number '" + tokens[4] + "'");
    }
  } catch (const InvalidCarException&) {
    throw;
  } catch (const std::exception&) {
    throw InvalidCarException("car " + std::to_string(id) +
                              ": consumption is not a number '" + tokens[4] + "'");
  }

  if (consumption < 0) {
    throw InvalidCarException("car " + std::to_string(id) +
                              ": negative consumption " + std::to_string(consumption));
  }

  return Car(id, type, passengers, isDining, consumption);
}

std::vector<Car> LinesCarReader::readAll(Stats& stats) {
  std::ifstream file(filePath);
  if (!file) {
    throw ConfigException("Cannot open cars input file: " + filePath);
  }

  std::vector<Car> cars;
  std::string line;
  int lineNumber = 0;

  while (std::getline(file, line)) {
    ++lineNumber;
    if (line.find_first_not_of(" \t\r\n") == std::string::npos) {
      continue;
    }
    ++stats.total;
    try {
      Car car = parseLine(line, lineNumber);
      logger.trace("Read car " + std::to_string(car.id()));
      cars.push_back(car);
    } catch (const InvalidCarException& error) {
      ++stats.rejected;
      logger.error("Car rejected: " + std::string(error.what()));
    }
  }

  return cars;
}
