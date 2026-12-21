// -----------------------------------------------------------------------------
//  Copyright (c) 2026 @DMsuDev. Licensed under the MIT License.
//  See LICENSE file in the project root for full license text.
// -----------------------------------------------------------------------------

#include "foundry/foundry.h"

#include <gtest/gtest.h>

// ============================================================================
// Umbrella header
// ============================================================================

TEST(UmbrellaHeader, ResultUsableAfterFlags)
{
    const auto r = foundry::types::Result<int, int>::ok(1);   // T == E on purpose
    EXPECT_EQ(r.value(), 1);
}

TEST(UmbrellaHeader, VersionIsAvailable)
{
    EXPECT_FALSE(foundry::version::current.core_string().empty());
}

#if !defined(FOUNDRY_VERSION_MAJOR) || FOUNDRY_VERSION_MAJOR < 0
    #error "FOUNDRY_VERSION_MAJOR must be usable in #if"
#endif

TEST(UmbrellaHeader, VersionMacrosMatchCurrent)
{
    using foundry::version::current;

    EXPECT_EQ(current.major(), static_cast<std::uint32_t>(FOUNDRY_VERSION_MAJOR));
    EXPECT_EQ(current.minor(), static_cast<std::uint32_t>(FOUNDRY_VERSION_MINOR));
    EXPECT_EQ(current.patch(), static_cast<std::uint32_t>(FOUNDRY_VERSION_PATCH));
    EXPECT_EQ(current.to_string(), FOUNDRY_VERSION_STRING);
}
