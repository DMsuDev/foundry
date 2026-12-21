// -----------------------------------------------------------------------------
//  Copyright (c) 2026 @DMsuDev. Licensed under the MIT License.
//  See LICENSE file in the project root for full license text.
// -----------------------------------------------------------------------------

#include <foundry/foundry.h>
#include <iostream>

enum class Smoke : unsigned { A = 1, B = 2 };
FOUNDRY_DECLARE_FLAGS(Smoke)

int main()
{
    { // <-- Scope guard example
        FOUNDRY_SCOPE_EXIT {
            std::cout << "Scope exited" << std::endl;
        };
    } // <-- End of scope guard example

    const bool ok = foundry::types::Result<int, int>::ok(1).value() == 1
        && (Smoke::A | Smoke::B).bits() == 3u
        && !foundry::version::current.core_string().empty();
    return ok ? 0 : 1;
}
