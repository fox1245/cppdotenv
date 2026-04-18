#include <gtest/gtest.h>

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>

#include "cppdotenv/dotenv.hpp"

namespace fs = std::filesystem;

namespace {

fs::path make_tmpdir(const std::string& tag) {
    auto dir = fs::temp_directory_path() /
               ("cppdotenv_" + tag + "_" + std::to_string(::getpid()) + "_" + std::to_string(std::rand()));
    fs::create_directories(dir);
    return dir;
}

void write_file(const fs::path& p, const std::string& content) {
    std::ofstream f(p, std::ios::binary);
    f << content;
}

std::string read_file(const fs::path& p) {
    std::ifstream f(p, std::ios::binary);
    std::string s((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
    return s;
}

}  // namespace

TEST(Files, DotenvValuesReadsFile) {
    auto dir = make_tmpdir("values");
    auto p = dir / ".env";
    write_file(p, "FOO=bar\nBAZ=qux\n");

    auto d = cppdotenv::dotenv_values(p);
    EXPECT_EQ(d["FOO"], "bar");
    EXPECT_EQ(d["BAZ"], "qux");
    fs::remove_all(dir);
}

TEST(Files, LoadDotenvSetsEnvWithoutOverride) {
    auto dir = make_tmpdir("load");
    auto p = dir / ".env";
    write_file(p, "CPPDOTENV_NEW_KEY=fresh\nCPPDOTENV_PREEXISTING=from_file\n");

    ::setenv("CPPDOTENV_PREEXISTING", "from_env", 1);
    ::unsetenv("CPPDOTENV_NEW_KEY");

    ASSERT_TRUE(cppdotenv::load_dotenv(p, /*override_existing=*/false));
    EXPECT_STREQ(std::getenv("CPPDOTENV_NEW_KEY"), "fresh");
    EXPECT_STREQ(std::getenv("CPPDOTENV_PREEXISTING"), "from_env");

    ::unsetenv("CPPDOTENV_NEW_KEY");
    ::unsetenv("CPPDOTENV_PREEXISTING");
    fs::remove_all(dir);
}

TEST(Files, LoadDotenvOverrideReplacesExisting) {
    auto dir = make_tmpdir("load_over");
    auto p = dir / ".env";
    write_file(p, "CPPDOTENV_OVR=from_file\n");

    ::setenv("CPPDOTENV_OVR", "from_env", 1);
    ASSERT_TRUE(cppdotenv::load_dotenv(p, /*override_existing=*/true));
    EXPECT_STREQ(std::getenv("CPPDOTENV_OVR"), "from_file");

    ::unsetenv("CPPDOTENV_OVR");
    fs::remove_all(dir);
}

TEST(Files, FindDotenvWalksUp) {
    auto dir = make_tmpdir("find");
    auto sub = dir / "a" / "b" / "c";
    fs::create_directories(sub);
    auto p = dir / ".env";
    write_file(p, "X=1\n");

    auto found = cppdotenv::find_dotenv(".env", sub);
    EXPECT_EQ(fs::weakly_canonical(found), fs::weakly_canonical(p));
    fs::remove_all(dir);
}

TEST(Files, SetKeyInsertsThenUpdates) {
    auto dir = make_tmpdir("set");
    auto p = dir / ".env";
    write_file(p, "A=1\nB=2\n");

    ASSERT_TRUE(cppdotenv::set_key(p, "C", "three"));
    auto d1 = cppdotenv::dotenv_values(p);
    EXPECT_EQ(d1["C"], "three");

    ASSERT_TRUE(cppdotenv::set_key(p, "A", "updated"));
    auto d2 = cppdotenv::dotenv_values(p);
    EXPECT_EQ(d2["A"], "updated");
    EXPECT_EQ(d2["B"], "2");
    EXPECT_EQ(d2["C"], "three");

    fs::remove_all(dir);
}

TEST(Files, UnsetKeyRemovesLine) {
    auto dir = make_tmpdir("unset");
    auto p = dir / ".env";
    write_file(p, "A=1\nB=2\nC=3\n");

    ASSERT_TRUE(cppdotenv::unset_key(p, "B"));
    auto d = cppdotenv::dotenv_values(p);
    EXPECT_EQ(d.count("B"), 0u);
    EXPECT_EQ(d["A"], "1");
    EXPECT_EQ(d["C"], "3");

    EXPECT_FALSE(cppdotenv::unset_key(p, "NOPE"));
    fs::remove_all(dir);
}

TEST(Files, GetKeyReturnsValueOrNullopt) {
    auto dir = make_tmpdir("get");
    auto p = dir / ".env";
    write_file(p, "A=hello\n");

    auto v = cppdotenv::get_key(p, "A");
    ASSERT_TRUE(v.has_value());
    EXPECT_EQ(*v, "hello");
    EXPECT_FALSE(cppdotenv::get_key(p, "MISSING").has_value());
    fs::remove_all(dir);
}
