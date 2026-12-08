#include <cassert>
#include <exception>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "car.h"
#include "car_station.h"
#include "circular_queue.h"
#include "config.h"
#include "dispatcher.h"
#include "exceptions.h"
#include "lines_car_reader.h"
#include "linked_queue.h"
#include "logger.h"
#include "logger_factory.h"
#include "station_factory.h"
#include "stats.h"
#include "two_stack_queue.h"

void runQueueSelfTests() {
  CircularQueue<int> circular(2);
  circular.enqueue(10);
  circular.enqueue(20);
  assert(circular.isFull());
  assert(circular.dequeue() == 10);
  circular.enqueue(30);
  assert(circular.dequeue() == 20);
  assert(circular.dequeue() == 30);
  assert(circular.isEmpty());

  LinkedQueue<std::string> linked;
  linked.enqueue("first");
  linked.enqueue("second");
  assert(linked.size() == 2);
  assert(linked.dequeue() == "first");
  assert(linked.dequeue() == "second");

  TwoStackQueue<int> twoStack;
  twoStack.enqueue(1);
  twoStack.enqueue(2);
  twoStack.enqueue(3);
  assert(twoStack.dequeue() == 1);
  twoStack.enqueue(4);
  assert(twoStack.dequeue() == 2);
  assert(twoStack.dequeue() == 3);
  assert(twoStack.dequeue() == 4);

  std::cout << "All three generic queue implementations passed self-tests.\n";
}

int main(int argc, char* argv[]) {
  if (argc < 2) {
    std::cerr << "Usage: " << argv[0] << " <config-file> | --test-queues\n";
    return 1;
  }

  const std::string arg = argv[1];
  if (arg == "--test-queues") {
    runQueueSelfTests();
    return 0;
  }

  try {
    Config config = Config::load(arg);
    LoggerFactory loggerFactory(config);
    Logger mainLogger = loggerFactory.create("Main");
    Logger dispatcherLogger = loggerFactory.create("Dispatcher");

    for (const auto& warning : loggerFactory.startupWarnings()) {
      mainLogger.warn(warning);
    }

    const std::string inputPath = config.getOr("input", "cars.txt");
    int serveEvery = 5;
    try {
      serveEvery = std::stoi(config.getOr("serve.every", "5"));
    } catch (const std::exception&) {
      throw ConfigException("Invalid serve.every value in config");
    }

    Stats stats;
    StationFactory stationFactory(loggerFactory, stats);
    std::vector<std::unique_ptr<CarStation>> stations;

    const std::string prefix = "station.";
    for (const auto& [key, spec] : config.entriesWithPrefix(prefix)) {
      const std::string stationName = key.substr(prefix.size());
      try {
        stations.push_back(stationFactory.create(stationName, spec));
      } catch (const ConfigException& error) {
        mainLogger.error(error.what());
      }
    }

    std::unique_ptr<CarReader> reader = std::make_unique<LinesCarReader>(
        inputPath, loggerFactory.create("CarReader"));
    const std::vector<Car> cars = reader->readAll(stats);

    Dispatcher dispatcher(std::move(stations), serveEvery, dispatcherLogger);
    for (const Car& car : cars) {
      try {
        dispatcher.dispatch(car);
      } catch (const NoStationException& error) {
        ++stats.unserved;
        dispatcherLogger.error(error.what());
      }
    }
    dispatcher.finish();

    mainLogger.info("Simulation complete");
    std::cout << stats.toJsonString() << '\n';
  } catch (const ConfigException& error) {
    std::cerr << "ERROR: " << error.what() << '\n';
    return 1;
  } catch (const std::exception& error) {
    std::cerr << "ERROR: " << error.what() << '\n';
    return 1;
  }

  return 0;
}
