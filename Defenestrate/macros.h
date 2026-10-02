#pragma once

#ifndef DISABLE_COPY
#define DISABLE_COPY(C) C(const C&)=delete; auto operator=(const C&) noexcept -> C& = delete;
#endif // !DISABLE_COPY

#ifndef DISABLE_MOVE
#define DISABLE_MOVE(C) C(C&&) = delete; auto operator=(C&&) noexcept -> C& = delete;
#endif // !DISABLE_MOVE

#ifndef DISABLE_COPY_MOVE
#define DISABLE_COPY_MOVE(C) DISABLE_MOVE(C) DISABLE_COPY(C)
#endif // !DISABLE_COPY_MOVE


