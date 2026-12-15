#pragma once

#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <source_location>
#include <deque>
#include <unordered_map>

enum logLevel {Debug, Info, Warning, Error, Critical};

struct logRecord {
    logLevel level;
    std::string message;
    std::size_t line;
    std::string timestamp;
    std::string file;
};

std::string constructLogOutputMessage(const logRecord& rec, const bool& outputTime);

class LoggerHandler {
    public:
        LoggerHandler();
        ~LoggerHandler();

        virtual void handle(const logRecord& rec) {std::cout << "1\n";};
        virtual void onClear() {}
};

class ConsoleHandler : public LoggerHandler {
    private:
        bool _outTime;

    public:
        ConsoleHandler(const bool& outputTimestamps = true);
        ~ConsoleHandler();

        void handle(const logRecord& rec) override;
        void onClear() override;
};

class FileHandler : public LoggerHandler {
    private:
        bool _outTime;
        std::string _fileName;
        std::ofstream _outputStream;

    public:
        FileHandler(const std::string& fileName);
        ~FileHandler();

        void handle(const logRecord& rec) override;
        void onClear() override;
};

class Logger {
    private:
        int _maxLogSize;
        
        logLevel _loggingLevel;

        std::deque<logRecord> _recLog;
        std::vector<LoggerHandler*> _handlers;

        std::string getTimeStr();

        logRecord createBasicRecord(const logLevel& level, const std::string& msg, const std::string& fileName, const size_t& line);

        void resizeRecLog();

        void addToStats(const logRecord& rec);
        void writeLog(const logRecord& rec);

    public:
        Logger(const logLevel& level = logLevel::Warning, const int& logStatisticsSize = 5, const std::vector<LoggerHandler*>& logHandlers = {});
        //~Logger(); # won't ever be called with current setup

        void setLogLevel(const logLevel& level);
        void setLogSize(const int& size);

        std::vector<logRecord> getByLevel(const logLevel& level);
        std::unordered_map<logLevel, unsigned int> getLogStats();
        std::unordered_map<logLevel, std::vector<logRecord>> groupLogByLevel();
        int size();

        // clears the runtime log and calls onClear() for each handler
        void clearLog();

        void log(const logLevel& level, const std::string& msg, const std::string& __filenameDontTouch = std::source_location::current().file_name(), size_t __lineDontTouch = std::source_location::current().line());

        void debug(const std::string& msg, const std::string& __filenameDontTouch = std::source_location::current().file_name());
        void info(const std::string& msg, const std::string& __filenameDontTouch = std::source_location::current().file_name());
        void warning(const std::string& msg, const std::string& __filenameDontTouch = std::source_location::current().file_name());
        void error(const std::string& errMsg, const std::string& __filenameDontTouch = std::source_location::current().file_name(), size_t __lineDontTouch = std::source_location::current().line());
        void critical(const std::string& errMsg, const std::string& __filenameDontTouch = std::source_location::current().file_name(), size_t __lineDontTouch = std::source_location::current().line());

        logRecord  operator [] (std::size_t idx) const;
        logRecord& operator [] (std::size_t idx);

        std::deque<logRecord>::iterator begin() {return _recLog.begin();}
        std::deque<logRecord>::iterator end() {return _recLog.end();}
};

void initLogger(const logLevel& level = logLevel::Warning, const int& logStatisticsSize = 5, const std::vector<LoggerHandler*>& logHandlers = {});
Logger& logger();