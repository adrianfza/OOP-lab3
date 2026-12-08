#ifndef STATION_FACTORY_H
#define STATION_FACTORY_H

#include <memory>
#include <string>
#include "car_station.h"
#include "logger_factory.h"
#include "stats.h"

class StationFactory {
 private:
  const LoggerFactory& loggerFactory;
  Stats& stats;
  Logger logger;

 public:
  StationFactory(const LoggerFactory& loggerFactory, Stats& stats);
  std::unique_ptr<CarStation> create(const std::string& stationName,
                                     const std::string& spec) const;
};

#endif
