#pragma once

#define DFS_LOG_WARN_ENABLED 1
#define DFS_LOG_INFO_ENABLED 1
#define DFS_LOG_DEBUG_ENABLED 1
#define DFS_LOG_TRACE_ENABLED 1

#ifdef RELEASE
#define DFS_LOG_DEBUG_ENABLED 0
#define DFS_LOG_TRACE_ENABLED 0
#endif // RELEASE

namespace Defenestrate
{
	enum LogLevel
	{
		LogLevelFatal = 0,
		LogLevelError = 1,
		LogLevelWarn = 2,
		LogLevelInfo = 3,
		LogLevelDebug = 4,
		LogLevelTrace = 5
	};
		
	void LogOutput(LogLevel level, const char* message, ...);

#ifndef DFS_FATAL
#define DFS_FATAL(message, ...) Defenestrate::LogOutput(Defenestrate::LogLevelFatal, message, ##__VA_ARGS__);
#endif // !DFS_FATAL

#ifndef DFS_ERROR
#define DFS_ERROR(message, ...) Defenestrate::LogOutput(Defenestrate::LogLevelError, message, ##__VA_ARGS__);
#endif // !DFS_ERROR

		// Warn, Info, Debug, And Trace can be disabled. Fatal and Error cannot

#if DFS_LOG_WARN_ENABLED == 1
#define DFS_WARN(message, ...) Defenestrate::LogOutput(Defenestrate::LogLevelWarn, message, ##__VA_ARGS__);
#else
#define DFS_WARN(message, ...)
#endif

#if DFS_LOG_INFO_ENABLED == 1
#define DFS_INFO(message, ...) Defenestrate::LogOutput(Defenestrate::LogLevelInfo, message, ##__VA_ARGS__);
#else
#define DFS_INFO(message, ...)
#endif

#if DFS_LOG_DEBUG_ENABLED == 1
#define DFS_DEBUG(message, ...) Defenestrate::LogOutput(Defenestrate::LogLevelDebug, message, ##__VA_ARGS__);
#else
#define DFS_DEBUG(message, ...)
#endif

#if DFS_LOG_TRACE_ENABLED == 1
#define DFS_TRACE(message, ...) Defenestrate::LogOutput(Defenestrate::LogLevelTrace, message, ##__VA_ARGS__);
#else
#define DFS_TRACE(message, ...)
#endif
	
}