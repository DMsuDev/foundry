// -----------------------------------------------------------------------------
//  Copyright (c) 2026 @DMsuDev. Licensed under the MIT License.
//  See LICENSE file in the project root for full license text.
// -----------------------------------------------------------------------------

#include "foundry/platform/paths.h"

#include <cstddef>
#include <system_error>
#include <filesystem>
#include <vector>

#if defined(_WIN32)
    #ifndef WIN32_LEAN_AND_MEAN
        #define WIN32_LEAN_AND_MEAN
    #endif
    #include <windows.h>
#elif defined(__linux__)
    #include <cerrno>
    #include <limits.h>
    #include <unistd.h>
#elif defined(__APPLE__)
    #include <cstdint>
    #include <mach-o/dyld.h>
#endif

namespace foundry::platform {

// ============================================================================
// Working directory
// ============================================================================

std::filesystem::path working_directory(std::error_code& ec) noexcept
{
    return std::filesystem::current_path(ec);
}

std::filesystem::path working_directory()
{
    std::error_code ec;
    auto path = working_directory(ec);
    if (ec)
        throw std::system_error(ec, "Failed to retrieve working directory");
    return path;
}

// ============================================================================
// Executable path
// ============================================================================

std::filesystem::path executable_path(std::error_code& ec) noexcept
{
#if defined(__EMSCRIPTEN__)
    // WASM modules are loaded from a URL, not from a file on MEMFS.
    // There is no meaningful "executable path" to return.
    ec = std::make_error_code(std::errc::not_supported);
    return {};

#elif defined(_WIN32)
    std::vector<wchar_t> buffer(MAX_PATH);
    while (true)
    {
        const DWORD size = GetModuleFileNameW(nullptr, buffer.data(), static_cast<DWORD>(buffer.size()));
        if (size == 0)
        {
            ec = std::error_code(static_cast<int>(GetLastError()), std::system_category());
            return {};
        }
        if (size < buffer.size())
        {
            ec.clear();
            return std::filesystem::path(buffer.data(), buffer.data() + size);
        }
        buffer.resize(buffer.size() * 2);
    }

#elif defined(__linux__)
    std::vector<char> buffer(PATH_MAX);
    while (true)
    {
        const ssize_t size = readlink("/proc/self/exe", buffer.data(), buffer.size());
        if (size < 0)
        {
            ec = std::error_code(errno, std::generic_category());
            return {};
        }
        if (static_cast<std::size_t>(size) < buffer.size())
        {
            ec.clear();
            return std::filesystem::path(buffer.data(), buffer.data() + size);
        }
        buffer.resize(buffer.size() * 2);
    }

#elif defined(__APPLE__)
    uint32_t size = 0;
    _NSGetExecutablePath(nullptr, &size);

    std::vector<char> buffer(size);
    if (_NSGetExecutablePath(buffer.data(), &size) != 0)
    {
        ec = std::make_error_code(std::errc::io_error);
        return {};
    }

    std::error_code canon_ec;
    const auto canonical = std::filesystem::canonical(buffer.data(), canon_ec);
    if (canon_ec)
    {
        ec = canon_ec;
        return {};
    }

    ec.clear();
    return canonical;

#else
    ec = std::make_error_code(std::errc::not_supported);
    return {};
#endif
}

std::filesystem::path executable_path()
{
    std::error_code ec;
    auto path = executable_path(ec);
    if (ec)
        throw std::system_error(ec, "Failed to retrieve executable path");
    return path;
}

// ============================================================================
// Executable directory
// ============================================================================

std::filesystem::path executable_directory(std::error_code& ec) noexcept
{
    const auto path = executable_path(ec);
    if (ec)
        return {};
    return path.parent_path();
}

std::filesystem::path executable_directory()
{
    std::error_code ec;
    auto path = executable_directory(ec);
    if (ec)
        throw std::system_error(ec, "Failed to retrieve executable directory");
    return path;
}

// ============================================================================
// Temporary directory
// ============================================================================
// Note: On Emscripten, MEMFS is exposed through the standard <filesystem>
// APIs, so no special linking or flags are needed.

std::filesystem::path temp_directory(std::error_code& ec) noexcept
{
#if defined(__EMSCRIPTEN__)
    // MEMFS creates /tmp at runtime startup, so this is normally a no-op.
    // We still guard against it in case a custom FS mount or future Emscripten
    // change removes the implicit /tmp. The cost is one stat() call.
    const std::filesystem::path tmp{"/tmp"};
    std::filesystem::create_directories(tmp, ec);
    if (ec)
        return {};
    return tmp;
#else
    return std::filesystem::temp_directory_path(ec);
#endif
}

std::filesystem::path temp_directory()
{
    std::error_code ec;
    auto path = temp_directory(ec);
    if (ec)
        throw std::system_error(ec, "Failed to retrieve temporary directory");
    return path;
}

} // namespace foundry::platform
