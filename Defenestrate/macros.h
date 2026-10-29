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

#ifndef ENUM_CLASS_BITWISE_OPERATORS
#define ENUM_CLASS_BITWISE_OPERATORS(EnumType)                                \
inline EnumType operator|(EnumType lhs, EnumType rhs) {                       \
    using underlying = std::underlying_type_t<EnumType>;                      \
    return static_cast<EnumType>(static_cast<underlying>(lhs) |               \
                                  static_cast<underlying>(rhs));               \
}                                                                              \
inline EnumType operator&(EnumType lhs, EnumType rhs) {                        \
    using underlying = std::underlying_type_t<EnumType>;                      \
    return static_cast<EnumType>(static_cast<underlying>(lhs) &               \
                                  static_cast<underlying>(rhs));               \
}                                                                              \
inline EnumType operator^(EnumType lhs, EnumType rhs) {                        \
    using underlying = std::underlying_type_t<EnumType>;                      \
    return static_cast<EnumType>(static_cast<underlying>(lhs) ^               \
                                  static_cast<underlying>(rhs));               \
}                                                                              \
inline EnumType operator~(EnumType lhs) {                                      \
    using underlying = std::underlying_type_t<EnumType>;                      \
    return static_cast<EnumType>(~static_cast<underlying>(lhs));               \
}                                                                              \
inline EnumType& operator|=(EnumType& lhs, EnumType rhs) {                     \
    lhs = lhs | rhs;                                                           \
    return lhs;                                                                \
}                                                                              \
inline EnumType& operator&=(EnumType& lhs, EnumType rhs) {                     \
    lhs = lhs & rhs;                                                           \
    return lhs;                                                                \
}                                                                              \
inline EnumType& operator^=(EnumType& lhs, EnumType rhs) {                     \
    lhs = lhs ^ rhs;                                                           \
    return lhs;                                                                \
}
#endif

constexpr size_t ROUNDUP(const size_t& toRound, const size_t& multiple)
{
	if (multiple == 0) return toRound;
	size_t remainder = toRound % multiple;
	if (remainder == 0)return toRound;
	return toRound + multiple - remainder;
}
