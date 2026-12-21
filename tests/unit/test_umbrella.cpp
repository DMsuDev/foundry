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
