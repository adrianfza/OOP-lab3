#include "logger_factory.h"

#include <sstream>
#include "console_sink.h"
#include "exceptions.h"
#include "file_sink.h"
#include "json_formatter.h"
#include "multi_sink.h"
#include "pattern_formatter.h"

std::string LoggerFactory::trim(const std::string& text) {
  const auto start = text.find_first_not_of(" \t\r\n");
  if (start == std::string::npos) {
    return "";
  }
  const auto end = text.find_last_not_of(" \t\r\n");
  return text.substr(start, end - start + 1);
}

LoggerFactory::LoggerFactory(const Config& config) {
  const auto levelOpt = config["log.level"];
  if (!levelOpt) {
    warnings.push_back("Missing log.level, using default INFO");
    level = LogLevel::INFO;
  } else {
    level = parseLogLevel(*levelOpt);
  }

  const auto formatOpt = config["log.format"];
  std::string formatType = "pattern";
  if (!formatOpt) {
    warnings.push_back("Missing log.format, using default pattern");
  } else {
    formatType = *formatOpt;
  }

  if (formatType == "pattern") {
    const auto patternOpt = config["log.pattern"];
    if (!patternOpt) {
      warnings.push_back("Missing log.pattern, using default [%t] [%l] %n: %m");
      formatter = std::make_shared<PatternFormatter>();
    } else {
      formatter = std::make_shared<PatternFormatter>(*patternOpt);
    }
  } else if (formatType == "json") {
    formatter = std::make_shared<JsonFormatter>();
  } else {
    throw ConfigException("Unknown log.format: " + formatType);
  }

  const auto sinksOpt = config["log.sinks"];
  std::string sinksText = "console";
  if (!sinksOpt) {
    warnings.push_back("Missing log.sinks, using default console");
  } else {
    sinksText = *sinksOpt;
  }

  std::vector<std::shared_ptr<Sink>> sinkList;
  std::istringstream stream(sinksText);
  std::string item;
  while (std::getline(stream, item, ',')) {
    const std::string name = trim(item);
    if (name.empty()) {
      continue;
    }
    if (name == "console") {
      sinkList.push_back(std::make_shared<ConsoleSink>());
    } else if (name == "file") {
      const auto fileOpt = config["log.file"];
      if (!fileOpt || fileOpt->empty()) {
        throw ConfigException("log.sinks includes 'file' but log.file is missing");
      }
      sinkList.push_back(std::make_shared<FileSink>(*fileOpt));
    } else {
      throw ConfigException("Unknown sink in log.sinks: " + name);
    }
  }

  if (sinkList.empty()) {
    throw ConfigException("No valid sinks configured in log.sinks");
  }

  if (sinkList.size() == 1) {
    sink = sinkList[0];
  } else {
    auto multi = std::make_shared<MultiSink>();
    for (const auto& s : sinkList) {
      multi->addSink(s);
    }
    sink = multi;
  }
}

Logger LoggerFactory::create(const std::string& name) const {
  return Logger(name, level, formatter, sink);
}

const std::vector<std::string>& LoggerFactory::startupWarnings() const {
  return warnings;
}
