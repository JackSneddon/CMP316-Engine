#pragma once
#ifndef DFS_MACROS
#define DFS_MACROS

#define DISABLE_COPY(C)\C(const C&)=delete;\auto operator=(const C&) noexcept -> C& = delete;
#define DISABLE_MOVE(C)\C(C&&) = delete;\auto operator=(C&&) noexcept -> C& = delete;

#define DISABLE_COPY_MOVE(C) DISABLE_MOVE(C) DISABLE_COPY(C)

#endif // !DFS_MACROS
