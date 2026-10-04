#include "Logger.h"
#include "Asserts.h"
#include <stdio.h>
#include <string.h>
#include <stdarg.h>


void Defenestrate::Logging::LogOutput(LogLevel level, const char* message, ...)
{
	static const char* levels[6] = { "[DFS FATAL]: ", "[DFS ERROR]: ", "[DFS WARN]: ", "[DFS INFO]: ", "[DFS DEBUG]: ", "[DFS TRACE]: " };
	bool error = level < 2;

	// Technically imposes a character limit, but should not be reached
	char msg[16000];
	memset(msg, 0, sizeof(msg));

	va_list argPtr;
	va_start(argPtr, message);
	vsnprintf(msg, 16000, message, argPtr);
	va_end(argPtr);

	sprintf(msg, "%s%s\n", levels[level], msg);

	printf("%s", msg);
}

void Defenestrate::Logging::ReportAssertionFailure(const char* expression, const char* message, const char* file, int line)
{
	LogOutput(LogLevelFatal, "Assertion Failure: %s | message: '%s' | file: %s | line: %d\n", expression, message, file, line);
}