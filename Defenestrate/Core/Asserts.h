#pragma once


#ifdef _DEBUG
#define DFS_ASSERTIONS_ENABLED
#endif

#ifdef DFS_ASSERTIONS_ENABLED

#if _MSC_VER // for different compilers being different
#include <intrin.h>
#define DFS_DEBUG_BREAK() __debugbreak()
#else
#define DFS_DEBUG_BREAK() __builtin_trap()
#endif

namespace Defenestrate {void ReportAssertionFailure(const char* expression, const char* message, const char* file, int line);  }

#define DFS_ASSERT(expr) {if(expr){}else{Defenestrate::ReportAssertionFailure(#expr, "", __FILE__, __LINE__); DFS_DEBUG_BREAK();}}
#define DFS_ASSERT_MSG(expr, msg) {if(expr){}else{Defenestrate::ReportAssertionFailure(#expr, msg, __FILE__, __LINE__); DFS_DEBUG_BREAK();}}


#else

#define DFS_ASSERT(expr) expr;
#define DFS_ASSERT_MSG(expr, msg) if(expr){}else{DFS_FATAL(msg);};
#define DFS_DEBUG_BREAK()

#endif // DFS_ASSERTIONS_ENABLED
