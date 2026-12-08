#include "stats.h"
#include <sstream>

std::string Stats::toJsonString() const {
  std::ostringstream out;
  out << "{\n"
      << "  \"TOTAL\": " << total << ", \"REJECTED\": " << rejected
      << ", \"SERVED\": " << served << ", \"UNSERVED\": " << unserved << ",\n"
      << "  \"ELECTRIC\": " << electric << ", \"GAS\": " << gas
      << ", \"PEOPLE\": " << people << ", \"ROBOTS\": " << robots << ",\n"
      << "  \"DINING\": " << dining << ", \"NOT_DINING\": " << notDining << ",\n"
      << "  \"DINING_BY\": {\"PEOPLE\": " << diningPeople
      << ", \"ROBOTS\": " << diningRobots << "},\n"
      << "  \"CONSUMPTION\": {\"ELECTRIC\": " << consumptionElectric
      << ", \"GAS\": " << consumptionGas << "}\n"
      << "}";
  return out.str();
}
