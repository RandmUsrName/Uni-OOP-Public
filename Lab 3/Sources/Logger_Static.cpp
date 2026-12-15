#include "Logger_Static.hpp"

// the static API part
namespace {
    Logger* s_LOGGER_INSTANCE = nullptr;
}

void initLogger(const logLevel& level, const int& logStatisticsSize, const std::vector<LoggerHandler*>& logHandlers) {
    if (s_LOGGER_INSTANCE != nullptr) {s_LOGGER_INSTANCE->warning("logger initialization re-attempted"); return;}
    s_LOGGER_INSTANCE = new Logger(level, logStatisticsSize, logHandlers);
}

Logger& logger() {
    if (s_LOGGER_INSTANCE == nullptr) {throw std::logic_error("logger() called before initialization. Make sure to initialize logger with initLogger() first");}

    return *s_LOGGER_INSTANCE;
}

// ==========================================================================
// Handlers

LoggerHandler::LoggerHandler() {}
LoggerHandler::~LoggerHandler() {}

FileHandler::FileHandler(const std::string& fileName) {
    _outputStream.open(fileName);

    if (!_outputStream.good()) {throw std::runtime_error("Logger: Coudln't create output stream");}
}
FileHandler::~FileHandler() {}
void FileHandler::handle(const logRecord& rec) {
    std::string msg = constructLogOutputMessage(rec, _outTime);

    _outputStream << msg << "\n";
    _outputStream.flush();
    if (!_outputStream.good()) {throw std::runtime_error("Logger: Error writing to ofstream");}
}
void FileHandler::onClear() {}

ConsoleHandler::ConsoleHandler(const bool& outputTimestamps) : _outTime(outputTimestamps) {}
ConsoleHandler::~ConsoleHandler() {}
void ConsoleHandler::handle(const logRecord& rec) {
    std::string msg = constructLogOutputMessage(rec, _outTime);

    std::cerr << msg << std::endl;
}
void ConsoleHandler::onClear() {}


// ==========================================================================
// Logger

Logger::Logger(const logLevel& level, const int& logSize, const std::vector<LoggerHandler*>& logHandlers) : _loggingLevel(level), _maxLogSize(logSize), _handlers(logHandlers) {}
//Logger::~Logger() {}

// Helpers

std::string constructLogOutputMessage(const logRecord& rec, const bool& outputTime) {
    std::string outputMsg = (outputTime ? rec.timestamp + " " : "");
    switch (rec.level) {
        case logLevel::Debug:
            outputMsg.append("[DBG] ");
            break;
        case logLevel::Info:
            outputMsg.append("[INFO] ");
            break;
        case logLevel::Warning:
            outputMsg.append("[WARN] ");
            break;
        case logLevel::Error:
            outputMsg.append("[ERR] ");
            break;
        case logLevel::Critical:
            outputMsg.append("[CRIT] ");
            break;
        default:
            outputMsg.append("[UNKNOWN] ");
            break;
    }
    outputMsg.append(rec.message);
    if (rec.level > logLevel::Warning) {outputMsg.append(" in file: <" + rec.file + "> at line <" + std::to_string(rec.line) + ">");}

    return outputMsg;
}

std::string Logger::getTimeStr() {
    auto time = std::chrono::system_clock::now();
    auto localTime = std::chrono::zoned_time(std::chrono::current_zone(), time);
    std::string formatedTime = std::format("{:%H:%M:%S}", localTime);
    int dotpos = formatedTime.find(".");
    if (dotpos != formatedTime.npos) {
        formatedTime = formatedTime.substr(0, dotpos);
    }

    return formatedTime;
}

logRecord Logger::createBasicRecord(const logLevel& level, const std::string& msg, const std::string& fileName, const size_t& line) {
    logRecord rec = logRecord();
    rec.level = level;
    rec.message = msg;
    rec.timestamp = getTimeStr();
    rec.line = line;
    rec.file = fileName;

    return rec;
}

void Logger::resizeRecLog() {
    auto beginAt = (_recLog.begin() + _maxLogSize) < _recLog.end() ? (_recLog.begin() + _maxLogSize) : _recLog.end();
    if (beginAt != _recLog.end()) {_recLog.erase(beginAt, _recLog.end());}
}

void Logger::addToStats(const logRecord& rec) {
    _recLog.push_front(rec);
    if (_maxLogSize > 0 && _recLog.size() >= _maxLogSize) {resizeRecLog();}
}

void Logger::writeLog(const logRecord& rec) {
    if (_maxLogSize != 0) {addToStats(rec);}

    for (LoggerHandler* handler : _handlers) {handler->handle(rec);}
}

// setters & getters

void Logger::setLogLevel(const logLevel& level) {_loggingLevel = level;}

void Logger::setLogSize(const int& size) {
    _maxLogSize = size;

    if (_maxLogSize == 0) {_recLog.clear();}
    else if (_maxLogSize > 0) {resizeRecLog();}
}

std::vector<logRecord> Logger::getByLevel(const logLevel& level) {
    std::vector<logRecord> output;
    for (const logRecord& rec : _recLog) {if (rec.level == level) {output.push_back(rec);}}

    return output;
}

std::unordered_map<logLevel, unsigned int> Logger::getLogStats() {
    std::unordered_map<logLevel, unsigned int> output;

    for (const logRecord& rec : _recLog) {
        if (output.contains(rec.level)) {output[rec.level] += 1;}
        else {output[rec.level] = 1;}
    }

    return output;
}

std::unordered_map<logLevel, std::vector<logRecord>> Logger::groupLogByLevel() {
    std::unordered_map<logLevel, std::vector<logRecord>> output;

    for (const logRecord& rec : _recLog) {
        if (output.contains(rec.level)) {output[rec.level].push_back(rec);}
        else {output[rec.level] = {rec};}
    }

    return output;
}

void Logger::clearLog() {
    _recLog.clear();
    for (LoggerHandler* handler : _handlers) {handler->onClear();}
}

// logging funcs

void Logger::log(
    const logLevel& level, const std::string& msg, const std::string& __filenameDontTouch, size_t __lineDontTouch
) {
    if (level < _loggingLevel) {return;}

    logRecord rec = createBasicRecord(level, msg, __filenameDontTouch, __lineDontTouch);
    writeLog(rec);
}

void Logger::debug(const std::string& msg, const std::string& __filenameDontTouch) {log(logLevel::Debug, msg, __filenameDontTouch, -1);}
void Logger::info(const std::string& msg, const std::string& __filenameDontTouch) {log(logLevel::Info, msg, __filenameDontTouch, -1);}
void Logger::warning(const std::string& msg, const std::string& __filenameDontTouch) {log(logLevel::Warning, msg, __filenameDontTouch, -1);}
void Logger::error(const std::string& errMsg, const std::string& __filenameDontTouch, size_t __lineDontTouch) {log(logLevel::Error, errMsg, __filenameDontTouch, __lineDontTouch);}
void Logger::critical(const std::string& errMsg, const std::string& __filenameDontTouch, size_t __lineDontTouch) {log(logLevel::Critical, errMsg, __filenameDontTouch, __lineDontTouch);}

logRecord Logger::operator [] (std::size_t idx) const {return _recLog[idx];}
logRecord& Logger::operator [] (std::size_t idx) {return _recLog[idx];}

int Logger::size() {return _recLog.size();}