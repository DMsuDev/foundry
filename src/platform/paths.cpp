// -----------------------------------------------------------------------------
//  Copyright (c) 2026 @DMsuDev. Licensed under the MIT License.
//  See LICENSE file in the project root for full license text.
// -----------------------------------------------------------------------------

#include "foundry/platform/paths.h"

#include <system_error>
#include <vector>

#if defined(__EMSCRIPTEN__)
    // Emscripten exposes MEMFS through the standard filesystem APIs.
#elif defined(_WIN32)
    #include <windows.h>
#elif defined(__linux__)
    #include <cerrno>
    #include <limits.h>
    #include <unistd.h>
#elif defined(__APPLE__)
    #include <limits.h>
    #include <mach-o/dyld.h>
#endif

namespace foundry::platform {

// ============================================================================
// Working directory (100% portable C++17)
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
// Executable path (OS-specific only where needed)
// ============================================================================

std::filesystem::path executable_path(std::error_code& ec) noexcept
{
#if defined(__EMSCRIPTEN__)
    // WebAssembly is loaded from a URL, not from an executable file in MEMFS.
    ec = std::make_error_code(std::errc::not_supported);
    return {};

#elif defined(_WIN32)
    std::vector<wchar_t> buffer(MAX_PATH);
    while (true)
    {
        DWORD size = GetModuleFileNameW(nullptr, buffer.data(), static_cast<DWORD>(buffer.size()));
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
    std::vector<char> buffer(256);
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
    auto canonical = std::filesystem::canonical(std::filesystem::path(buffer.data()), canon_ec);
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
    auto path = executable_path(ec);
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

std::filesystem::path temp_directory(std::error_code& ec) noexcept
{
#if defined(__EMSCRIPTEN__)
    const std::filesystem::path path{ "/tmp" };
    std::filesystem::create_directories(path, ec);
    if (ec)
        return {};
    return path;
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
