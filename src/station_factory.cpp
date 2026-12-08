#include "station_factory.h"

#include <sstream>
#include <vector>
#include "circular_queue.h"
#include "electric_station.h"
#include "exceptions.h"
#include "gas_station.h"
#include "linked_queue.h"
#include "no_dining.h"
#include "people_dinner.h"
#include "robot_dinner.h"
#include "two_stack_queue.h"

StationFactory::StationFactory(const LoggerFactory& loggerFactory, Stats& stats)
    : loggerFactory(loggerFactory),
      stats(stats),
      logger(loggerFactory.create("StationFactory")) {}

std::unique_ptr<CarStation> StationFactory::create(
    const std::string& stationName, const std::string& spec) const {
  std::istringstream iss(spec);
  std::vector<std::string> tokens;
  std::string token;
  while (iss >> token) {
    tokens.push_back(token);
  }

  if (tokens.size() < 3 || tokens.size() > 4) {
    throw ConfigException("Station '" + stationName + "' invalid spec: " + spec);
  }

  std::unique_ptr<Refuelable> fuel;
  if (tokens[0] == "ELECTRIC") {
    fuel = std::make_unique<ElectricStation>(
        stats, loggerFactory.create("ElectricStation"));
  } else if (tokens[0] == "GAS") {
    fuel = std::make_unique<GasStation>(
        stats, loggerFactory.create("GasStation"));
  } else {
    throw ConfigException("Station '" + stationName +
                          "' unknown fuel: " + tokens[0]);
  }

  std::unique_ptr<Dineable> dining;
  if (tokens[1] == "PEOPLE") {
    dining = std::make_unique<PeopleDinner>(
        stats, loggerFactory.create("PeopleDinner"));
  } else if (tokens[1] == "ROBOTS") {
    dining = std::make_unique<RobotDinner>(
        stats, loggerFactory.create("RobotDinner"));
  } else if (tokens[1] == "NONE") {
    dining = std::make_unique<NoDining>();
  } else {
    throw ConfigException("Station '" + stationName +
                          "' unknown dining: " + tokens[1]);
  }

  std::unique_ptr<Queue<Car>> queue;
  if (tokens[2] == "circular") {
    if (tokens.size() != 4) {
      throw ConfigException("Station '" + stationName +
                            "' circular queue requires capacity");
    }
    int capacity = 0;
    try {
      std::size_t pos = 0;
      capacity = std::stoi(tokens[3], &pos);
      if (pos != tokens[3].size() || capacity <= 0) {
        throw ConfigException("Station '" + stationName +
                              "' invalid capacity: " + tokens[3]);
      }
    } catch (const ConfigException&) {
      throw;
    } catch (const std::exception&) {
      throw ConfigException("Station '" + stationName +
                            "' invalid capacity: " + tokens[3]);
    }
    queue = std::make_unique<CircularQueue<Car>>(capacity);
  } else if (tokens[2] == "linked") {
    if (tokens.size() == 4 && tokens[3] != "0") {
      throw ConfigException("Station '" + stationName +
                            "' linked queue does not take capacity");
    }
    queue = std::make_unique<LinkedQueue<Car>>();
  } else if (tokens[2] == "twostack") {
    if (tokens.size() == 4 && tokens[3] != "0") {
      throw ConfigException("Station '" + stationName +
                            "' twostack queue does not take capacity");
    }
    queue = std::make_unique<TwoStackQueue<Car>>();
  } else {
    throw ConfigException("Station '" + stationName +
                          "' unknown queue type: " + tokens[2]);
  }

  logger.info("Built station " + stationName + " (" + tokens[0] + ", " +
              tokens[1] + ", " + tokens[2] + ")");

  return std::make_unique<CarStation>(
      stationName,
      std::move(queue),
      std::move(fuel),
      std::move(dining),
      loggerFactory.create("CarStation"),
      stats);
}
