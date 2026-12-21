// -----------------------------------------------------------------------------
//  Copyright (c) 2026 @DMsuDev. Licensed under the MIT License.
//  See LICENSE file in the project root for full license text.
// -----------------------------------------------------------------------------

#pragma once

// ============================================================================
// Internal helpers
// ============================================================================

/// @cond INTERNAL

// Stringification: two levels required to expand macros before quoting.
#define FOUNDRY_DETAIL_STRINGIFY_IMPL(x) #x
#define FOUNDRY_DETAIL_STRINGIFY(x)      FOUNDRY_DETAIL_STRINGIFY_IMPL(x)

// Token concatenation: two levels required to expand macros before pasting.
#define FOUNDRY_DETAIL_CONCAT_IMPL(a, b) a##b
#define FOUNDRY_DETAIL_CONCAT(a, b)      FOUNDRY_DETAIL_CONCAT_IMPL(a, b)

// Unique name generation based on the current source line.
// Keep __LINE__ for static locals: in an inline function the name must be the
// same in every translation unit.
#define FOUNDRY_DETAIL_UNIQUE_NAME(prefix) FOUNDRY_DETAIL_CONCAT(prefix, __LINE__)

// For automatic variables only: also unique for several uses on one line.
// The number can differ between translation units for the same inline function,
// which is harmless for automatic variables because they have no linkage.
#if defined(__clang__)
    // Recent Clang reports __COUNTER__ as a C2y extension at every use.
    #define FOUNDRY_DETAIL_UNIQUE_LOCAL_NAME(prefix)                  \
        _Pragma("clang diagnostic push")                              \
        _Pragma("clang diagnostic ignored \"-Wunknown-warning-option\"") \
        _Pragma("clang diagnostic ignored \"-Wc2y-extensions\"")        \
        FOUNDRY_DETAIL_CONCAT(prefix, __COUNTER__)                    \
        _Pragma("clang diagnostic pop")
#elif defined(__COUNTER__)
    #define FOUNDRY_DETAIL_UNIQUE_LOCAL_NAME(prefix) FOUNDRY_DETAIL_CONCAT(prefix, __COUNTER__)
#else
    #define FOUNDRY_DETAIL_UNIQUE_LOCAL_NAME(prefix) FOUNDRY_DETAIL_UNIQUE_NAME(prefix)
#endif

/// @endcond
