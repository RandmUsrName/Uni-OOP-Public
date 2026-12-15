#pragma once

#include <iostream>
#include <windows.h>

using namespace std;

// Load LoggerDLL
// =======================================================================
static void* (*Logger_Create)(bool, bool, const char*);
static void (*Logger_Destroy)(void*);

static void (*Logger_SetLevel)(void*, int);
static void (*Logger_SetWriteToConsole)(void*, bool);
static void (*Logger_SetWriteToFile)(void*, bool);

static void (*Logger_Debug)(void*, const char*);
static void (*Logger_Info)(void*, const char*);
static void (*Logger_Warning)(void*, const char*);
static void (*Logger_Error)(void*, const char*, size_t);
static void (*Logger_CriticalError)(void*, const char*, size_t);

static void LoadLogger() {
    HMODULE LoggerDLL = LoadLibraryA("Logger.dll");
    
    if (!LoggerDLL) {throw runtime_error("Failed to load Logger.dll");}

    Logger_Create = (void*(*)(bool, bool, const char*))GetProcAddress(LoggerDLL, "Logger_Create");
    Logger_Destroy = (void(*)(void*))GetProcAddress(LoggerDLL, "Logger_Destroy");

    Logger_SetLevel = (void(*)(void*, int))GetProcAddress(LoggerDLL, "Logger_SetLevel");
    Logger_SetWriteToConsole = (void(*)(void*, bool))GetProcAddress(LoggerDLL, "Logger_SetWriteToConsole");
    Logger_SetWriteToFile = (void(*)(void*, bool))GetProcAddress(LoggerDLL, "Logger_SetWriteToFile");

    Logger_Debug = (void(*)(void*, const char*))GetProcAddress(LoggerDLL, "Logger_Debug");
    Logger_Info = (void(*)(void*, const char*))GetProcAddress(LoggerDLL, "Logger_Info");
    Logger_Warning = (void(*)(void*, const char*))GetProcAddress(LoggerDLL, "Logger_Warning");
    Logger_Error = (void(*)(void*, const char*, size_t))GetProcAddress(LoggerDLL, "Logger_Error");
    Logger_CriticalError = (void(*)(void*, const char*, size_t))GetProcAddress(LoggerDLL, "Logger_Critical");
}
#define createLogger() Logger_Create(true, true, __FILE__)
#define logDebug(logger, msg) Logger_Debug(logger, msg)
#define logInfo(logger, msg) Logger_Info(logger, msg)
#define logWarning(logger, msg) Logger_Warning(logger, msg)
#define logError(logger, msg) Logger_Error(logger, msg, __LINE__)
#define logCriticalError(logger, msg) Logger_CriticalError(logger, msg, __LINE__)
// =======================================================================