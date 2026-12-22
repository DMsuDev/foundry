// -----------------------------------------------------------------------------
//  Copyright (c) 2026 @DMsuDev. Licensed under the MIT License.
//  See LICENSE file in the project root for full license text.
// -----------------------------------------------------------------------------

#include "foundry/platform/paths.h"

#include <gtest/gtest.h>

#include <cstddef>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>
#include <system_error>

#if defined(_WIN32)
    #include <process.h>
#else
    #include <unistd.h>
#endif

namespace {

// Generates a collision-free suffix using process ID + monotonic counter
std::string unique_suffix()
{
    static int counter = 0;
#if defined(_WIN32)
    const auto pid = _getpid();
#else
    const auto pid = getpid();
#endif
    return std::to_string(pid) + "_" + std::to_string(++counter);
}

// RAII helper to restore the active working directory on scope exit
class WorkingDirGuard
{
public:
    WorkingDirGuard() : original_(std::filesystem::current_path()) {}
    ~WorkingDirGuard()
    {
        std::error_code ec;
        std::filesystem::current_path(original_, ec);
    }

private:
    std::filesystem::path original_;
};

// RAII helper to temporarily modify and restore an environment variable
class EnvVarGuard
{
public:
    EnvVarGuard(const char* name, const char* temp_value) : name_(name)
    {
#if defined(_WIN32)
        char* buf = nullptr;
        std::size_t len = 0;
        if (_dupenv_s(&buf, &len, name) == 0 && buf != nullptr)
        {
            had_value_ = true;
            old_value_ = buf;
            std::free(buf);
        }
#else
        if (const char* current = std::getenv(name))
        {
            had_value_ = true;
            old_value_ = current;
        }
#endif
        set(temp_value);
    }

    ~EnvVarGuard()
    {
        if (had_value_)
            set(old_value_.c_str());
        else
            unset();
    }

private:
    void set(const char* val)
    {
#if defined(_WIN32)
        _putenv_s(name_.c_str(), val ? val : "");
#else
        if (val)
            setenv(name_.c_str(), val, 1);
        else
            unsetenv(name_.c_str());
#endif
    }

    void unset()
    {
#if defined(_WIN32)
        _putenv_s(name_.c_str(), "");
#else
        unsetenv(name_.c_str());
#endif
    }

    std::string name_;
    std::string old_value_;
    bool had_value_ = false;
};

#if defined(__EMSCRIPTEN__)
// RAII helper to restore "/tmp" as a directory in MEMFS after blocking it
class EmscriptenTmpGuard
{
public:
    ~EmscriptenTmpGuard()
    {
        std::error_code ec;
        std::filesystem::remove_all("/tmp", ec);
        std::filesystem::create_directories("/tmp", ec);
    }
};
#endif

} // namespace

// =============================================================================
//  working_directory
// =============================================================================

TEST(WorkingDirectoryTest, ReturnsNonEmptyPath)
{
    const auto path = foundry::platform::working_directory();

    EXPECT_FALSE(path.empty());
}

TEST(WorkingDirectoryTest, PathIsAbsolute)
{
    const auto path = foundry::platform::working_directory();

    ASSERT_FALSE(path.empty());
    EXPECT_TRUE(path.is_absolute());
}

TEST(WorkingDirectoryTest, DirectoryExists)
{
    const auto path = foundry::platform::working_directory();

    ASSERT_FALSE(path.empty());
    EXPECT_TRUE(std::filesystem::exists(path));
    EXPECT_TRUE(std::filesystem::is_directory(path));
}

TEST(WorkingDirectoryTest, ErrorCodeOverloadSucceedsAndClearsPreviousError)
{
    std::error_code ec = std::make_error_code(std::errc::invalid_argument);

    const auto path = foundry::platform::working_directory(ec);

    EXPECT_FALSE(ec);
    EXPECT_FALSE(path.empty());
    EXPECT_EQ(path, foundry::platform::working_directory());
}

TEST(WorkingDirectoryTest, FailsWhenCurrentDirectoryIsDeleted)
{
#if defined(_WIN32) || defined(__EMSCRIPTEN__)
    GTEST_SKIP() << "Windows locks the active working directory and Emscripten MEMFS caches getcwd().";
#else
    WorkingDirGuard guard;

    const auto tmp = foundry::platform::temp_directory();
    const auto doomed_dir = tmp / ("foundry_doomed_cwd_" + unique_suffix());

    std::error_code setup_ec;
    std::filesystem::remove_all(doomed_dir, setup_ec);
    ASSERT_TRUE(std::filesystem::create_directories(doomed_dir, setup_ec));
    std::filesystem::current_path(doomed_dir, setup_ec);
    ASSERT_FALSE(setup_ec);

    // Delete the active directory while the process is still inside it
    ASSERT_TRUE(std::filesystem::remove(doomed_dir, setup_ec));

    std::error_code ec;
    const auto path = foundry::platform::working_directory(ec);
    EXPECT_TRUE(ec);
    EXPECT_TRUE(path.empty());

    EXPECT_THROW((void)foundry::platform::working_directory(), std::system_error);
#endif
}


// =============================================================================
//  executable_path
// =============================================================================

TEST(ExecutablePathTest, ReturnsNonEmptyPath)
{
#if defined(__EMSCRIPTEN__)
    EXPECT_THROW((void)foundry::platform::executable_path(), std::system_error);
#else
    const auto path = foundry::platform::executable_path();

    EXPECT_FALSE(path.empty());
#endif
}

TEST(ExecutablePathTest, PathIsAbsolute)
{
#if defined(__EMSCRIPTEN__)
    GTEST_SKIP() << "WebAssembly is loaded from a URL, not a virtual filesystem path.";
#else
    const auto path = foundry::platform::executable_path();

    ASSERT_FALSE(path.empty());
    EXPECT_TRUE(path.is_absolute());
#endif
}

TEST(ExecutablePathTest, FileExists)
{
#if defined(__EMSCRIPTEN__)
    GTEST_SKIP() << "The WebAssembly module is not a virtual filesystem file.";
#else
    const auto path = foundry::platform::executable_path();

    ASSERT_FALSE(path.empty());
    EXPECT_TRUE(std::filesystem::exists(path));
    EXPECT_TRUE(std::filesystem::is_regular_file(path));
#endif
}

TEST(ExecutablePathTest, ErrorCodeOverloadSucceedsAndClearsPreviousError)
{
    std::error_code ec = std::make_error_code(std::errc::io_error);

    const auto path = foundry::platform::executable_path(ec);

#if defined(__EMSCRIPTEN__)
    EXPECT_EQ(ec, std::make_error_code(std::errc::not_supported));
    EXPECT_TRUE(path.empty());
#else
    EXPECT_FALSE(ec);
    EXPECT_FALSE(path.empty());
    EXPECT_EQ(path, foundry::platform::executable_path());
#endif
}


// =============================================================================
//  executable_directory
// =============================================================================

TEST(ExecutableDirectoryTest, MatchesExecutableParent)
{
#if defined(__EMSCRIPTEN__)
    EXPECT_THROW((void)foundry::platform::executable_directory(), std::system_error);
#else
    const auto directory = foundry::platform::executable_directory();
    const auto executable = foundry::platform::executable_path();

    ASSERT_FALSE(directory.empty());
    ASSERT_FALSE(executable.empty());

    EXPECT_EQ(directory, executable.parent_path());
#endif
}

TEST(ExecutableDirectoryTest, DirectoryExists)
{
#if defined(__EMSCRIPTEN__)
    GTEST_SKIP() << "An executable directory does not exist under browser MEMFS.";
#else
    const auto directory = foundry::platform::executable_directory();

    ASSERT_FALSE(directory.empty());
    EXPECT_TRUE(std::filesystem::exists(directory));
    EXPECT_TRUE(std::filesystem::is_directory(directory));
#endif
}

TEST(ExecutableDirectoryTest, ErrorCodeOverloadSucceedsAndClearsPreviousError)
{
    std::error_code ec = std::make_error_code(std::errc::io_error);

    const auto directory = foundry::platform::executable_directory(ec);

#if defined(__EMSCRIPTEN__)
    EXPECT_EQ(ec, std::make_error_code(std::errc::not_supported));
    EXPECT_TRUE(directory.empty());
#else
    EXPECT_FALSE(ec);
    EXPECT_FALSE(directory.empty());
    EXPECT_EQ(directory, foundry::platform::executable_directory());
#endif
}

// =============================================================================
//  temp_directory
// =============================================================================

TEST(TempDirectoryTest, ReturnsNonEmptyPath)
{
    const auto path = foundry::platform::temp_directory();

    EXPECT_FALSE(path.empty());
}

TEST(TempDirectoryTest, PathIsAbsolute)
{
    const auto path = foundry::platform::temp_directory();

    ASSERT_FALSE(path.empty());
    EXPECT_TRUE(path.is_absolute());
}

TEST(TempDirectoryTest, DirectoryExists)
{
    const auto path = foundry::platform::temp_directory();

    ASSERT_FALSE(path.empty());
    EXPECT_TRUE(std::filesystem::exists(path));
    EXPECT_TRUE(std::filesystem::is_directory(path));
}

TEST(TempDirectoryTest, IsWritable)
{
    // Verify we can actually create a file in the temp directory,
    // since "exists" alone doesn't guarantee write permission.
    const auto tmp = foundry::platform::temp_directory();
    ASSERT_FALSE(tmp.empty());

    const auto probe = tmp / ("foundry_temp_probe_" + unique_suffix() + ".tmp");

    {
        std::ofstream file(probe);
        ASSERT_TRUE(file.is_open()) << "Could not create probe file in temp directory";
    }

    // Cleanup; don't leave artifacts on the test machine
    std::error_code ec;
    std::filesystem::remove(probe, ec);
    EXPECT_FALSE(ec);
}

TEST(TempDirectoryTest, ErrorCodeOverloadSucceedsAndClearsPreviousError)
{
    std::error_code ec = std::make_error_code(std::errc::permission_denied);

    const auto path = foundry::platform::temp_directory(ec);

    EXPECT_FALSE(ec);
    EXPECT_FALSE(path.empty());
    EXPECT_EQ(path, foundry::platform::temp_directory());
}

TEST(TempDirectoryTest, FailsWhenTempDirectoryCannotBeResolved)
{
#if defined(__EMSCRIPTEN__)
    EmscriptenTmpGuard tmp_guard;

    // Replace "/tmp" with a regular file so create_directories("/tmp") fails
    std::error_code setup_ec;
    std::filesystem::remove_all("/tmp", setup_ec);
    {
        std::ofstream blocker("/tmp");
        ASSERT_TRUE(blocker.is_open());
    }

    std::error_code ec;
    const auto path = foundry::platform::temp_directory(ec);
    if (!ec)
    {
        GTEST_SKIP() << "Emscripten libc++ create_directories() did not set error_code on existing file.";
    }

    EXPECT_TRUE(path.empty());
    EXPECT_THROW((void)foundry::platform::temp_directory(), std::system_error);

#elif defined(_WIN32)
    const auto base_tmp = foundry::platform::temp_directory();
    const auto invalid_path = base_tmp / ("foundry_invalid_tmp_" + unique_suffix()) / "nested";
    const std::string invalid_str = invalid_path.string();

    // GetTempPathW checks TMP, TEMP, then USERPROFILE
    EnvVarGuard g_tmp("TMP", invalid_str.c_str());
    EnvVarGuard g_temp("TEMP", invalid_str.c_str());
    EnvVarGuard g_profile("USERPROFILE", invalid_str.c_str());

    std::error_code ec;
    const auto path = foundry::platform::temp_directory(ec);
    if (!ec)
    {
        GTEST_SKIP() << "Windows GetTempPath fell back to a valid system directory (e.g. C:\\Windows).";
    }

    EXPECT_TRUE(path.empty());
    EXPECT_THROW((void)foundry::platform::temp_directory(), std::system_error);

#else
    const auto base_tmp = foundry::platform::temp_directory();
    const auto invalid_path = base_tmp / ("foundry_invalid_tmp_" + unique_suffix()) / "nested";
    const std::string invalid_str = invalid_path.string();

    // POSIX std::filesystem::temp_directory_path checks TMPDIR, TMP, TEMP, TEMPDIR
    EnvVarGuard g_tmpdir("TMPDIR", invalid_str.c_str());
    EnvVarGuard g_tmp("TMP", invalid_str.c_str());
    EnvVarGuard g_temp("TEMP", invalid_str.c_str());
    EnvVarGuard g_tempdir("TEMPDIR", invalid_str.c_str());

    std::error_code ec;
    const auto path = foundry::platform::temp_directory(ec);
    EXPECT_TRUE(ec);
    EXPECT_TRUE(path.empty());

    EXPECT_THROW((void)foundry::platform::temp_directory(), std::system_error);
#endif
}

// ============================================================================
// error_code overloads report allocation failure by throwing
// ============================================================================

TEST(PathTest, ErrorCodeOverloadsMayThrowOnAllocation)
{
    std::error_code ec;
    static_assert(!noexcept(foundry::platform::working_directory(ec)));
    static_assert(!noexcept(foundry::platform::executable_path(ec)));
    static_assert(!noexcept(foundry::platform::executable_directory(ec)));
    static_assert(!noexcept(foundry::platform::temp_directory(ec)));
    SUCCEED();
}
