#pragma once

#ifdef LOGGER_EXPORTS
    #define LOGGER_API __declspec(dllexport)
#else
    #define LOGGER_API __declspec(dllimport)
#endif

#include <fstream>
#include <iostream>
#include <string>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <source_location>

using namespace std;


extern "C" {
    // C interface functions
    LOGGER_API void* Logger_Create(bool writeLog, bool outputToConsole, const char* filename);
    LOGGER_API void Logger_Destroy(void* logger);

    LOGGER_API void Logger_SetLevel(void* logger, int level);
    LOGGER_API void Logger_SetWriteToFile(void* logger, bool doWrite);
    LOGGER_API void Logger_SetWriteToConsole(void* logger, bool doWrite);

    LOGGER_API void Logger_Debug(void* logger, const char* message);
    LOGGER_API void Logger_Info(void* logger, const char* message);
    LOGGER_API void Logger_Warning(void* logger, const char* message);
    LOGGER_API void Logger_Error(void* logger, const char* message, size_t line);
    LOGGER_API void Logger_Critical(void* logger, const char* message, size_t line);
}

class LOGGER_API Logger {
    public:
        class LoggerHandler {
            LoggerHandler();
            ~LoggerHandler();

            virtual void onCall(const string& msg);
        };

        class ConsoleHandler : public LoggerHandler {
            private:

            public:
                ConsoleHandler();
                ~ConsoleHandler();

                void onCall(const string& msg) override;
        };

        class FileHandler : public LoggerHandler {
            private:
                ofstream _outputStream;
                string _fileName;

            public:
                FileHandler(const string& fileName);
                ~FileHandler();

                void onCall(const string& msg) override;
        };

    private:
        bool _writeLog;
        bool _outputToConsole;
        bool _writeToSeparateFiles;
        bool _writeLogSource;

        int _loggingLevel;

        vector<string> _msgLog;
        vector<LoggerHandler> _handlers;

        string getTime();

    public:
        Logger(const bool& writeLog = true, const bool& outputToConsole = true, const vector<LoggerHandler>& logHandlers = {}, const string& __filenameDontTouch = source_location::current().file_name());

        ~Logger();
        void setLogLevel(int level);

        void writeToFile(bool doWrite);
        void writeToConsole(bool doWrite);

        void setWriteLogSource(bool doWrite);

        void debug(string message);
        void info(string message);
        void warning(string message);
        void error(string errorMessage, size_t Line = source_location::current().line());
        void criticalError(string errorMessage, size_t Line = source_location::current().line());
};