#include "Logger.h"
#include "Asserts.h"
#include <stdio.h>
#include <string.h>
#include <stdarg.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <stdlib.h>
#endif // _WIN32



void Defenestrate::LogOutput(LogLevel level, const char* message, ...)
{
	static const char* levels[6] = { "[Defenestrate FATAL]: ", "[Defenestrate ERROR]: ", "[Defenestrate WARN]: ", "[Defenestrate INFO]: ", "[Defenestrate DEBUG]: ", "[Defenestrate TRACE]: " };
	bool error = level < 2;

	// Technically imposes a character limit, but should not be reached
	char msg[16000];
	memset(msg, 0, sizeof(msg));

	va_list argPtr;
	va_start(argPtr, message);
	vsnprintf(msg, 16000, message, argPtr);
	va_end(argPtr);

#ifdef _WIN32
	static HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	static const int colours[6] = { 13,12,14,7,15,11 };
	SetConsoleTextAttribute(hConsole, colours[level]);
#else
	static const char* colours[6] = { "Color 04", "Color 0C", "Color 06", "Color 07", "Color 0F", "Color 09" };
	system(colours[level]);
#endif

	printf("%s%s\n", levels[level], msg);

}

#ifdef DFS_ASSERTIONS_ENABLED
void Defenestrate::ReportAssertionFailure(const char* expression, const char* message, const char* file, int line)
{
	LogOutput(LogLevelFatal, "Assertion Failure: %s | message: '%s' | file: %s | line: %d\n", expression, message, file, line);
}
#endif