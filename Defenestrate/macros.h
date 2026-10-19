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

#ifndef DEFAULT_COPY_MOVE
#define DEFAULT_COPY_MOVE(C) C(const C&)=default; auto operator=(const C&) noexcept -> C& = default; C(C&&) = default; auto operator=(C&&) noexcept -> C& = default;
#endif

constexpr size_t ROUNDUP(const size_t& toRound, const size_t& multiple)
{
	if (multiple == 0) return toRound;
	size_t remainder = toRound % multiple;
	if (remainder == 0)return toRound;
	return toRound + multiple - remainder;
}
