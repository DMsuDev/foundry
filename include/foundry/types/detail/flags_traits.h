// -----------------------------------------------------------------------------
//  Copyright (c) 2026 @DMsuDev. Licensed under the MIT License.
//  See LICENSE file in the project root for full license text.
// -----------------------------------------------------------------------------

#pragma once

#include <type_traits>
#include <utility>

/// @file flags_traits.h
/// @brief Internal opt-in trait for foundry::types::Flags<E>.

namespace foundry::types::detail {

/**
 * @brief Opt-in trait that enables Flags<E> for a given enum type.
 *
 * Enabled by FOUNDRY_ENABLE_FLAGS(E), or by specializing through
 * FOUNDRY_DECLARE_FLAGS(E) at global scope.
 * The default is std::false_type, which prevents accidental instantiation
 * of Flags<E> on arbitrary enums not designed as bitmasks.
 *
 * @tparam E Enum type to query.
 */
template <typename E, typename = void>
struct enable_flags : std::false_type {};

// FOUNDRY_ENABLE_FLAGS declares this function next to the enum, where
// argument-dependent lookup finds it.
template <typename E>
struct enable_flags<E, std::void_t<decltype(foundry_flags_enabled(std::declval<E>()))>>
    : std::true_type {};

/// @brief Convenience variable template.
template <typename E>
inline constexpr bool enable_flags_v = enable_flags<E>::value;

} // namespace foundry::types::detail
