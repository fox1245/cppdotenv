#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>

#include "cppdotenv/dotenv.hpp"

namespace fs = std::filesystem;

namespace {

fs::path tmp(const std::string& tag) {
    auto p = fs::temp_directory_path() /
             ("cppdotenv_" + tag + "_" + std::to_string(::getpid()) + "_" + std::to_string(std::rand()));
    fs::create_directories(p);
    return p;
}

void write_file(const fs::path& p, const std::string& s) {
    std::ofstream f(p, std::ios::binary);
    f << s;
}

std::string read_file(const fs::path& p) {
    std::ifstream f(p, std::ios::binary);
    std::stringstream ss;
    ss << f.rdbuf();
    return ss.str();
}

}  // namespace

TEST(QuoteStyle, PreservesDoubleQuotes) {
    auto dir = tmp("qs_dq");
    auto p = dir / ".env";
    write_file(p, "FOO=\"old\"\n");
    ASSERT_TRUE(cppdotenv::set_key(p, "FOO", "new"));
    auto content = read_file(p);
    EXPECT_NE(content.find("FOO=\"new\""), std::string::npos) << content;
    fs::remove_all(dir);
}

TEST(QuoteStyle, PreservesSingleQuotes) {
    auto dir = tmp("qs_sq");
    auto p = dir / ".env";
    write_file(p, "FOO='old'\n");
    ASSERT_TRUE(cppdotenv::set_key(p, "FOO", "new"));
    auto content = read_file(p);
    EXPECT_NE(content.find("FOO='new'"), std::string::npos) << content;
    fs::remove_all(dir);
}

TEST(QuoteStyle, PreservesUnquoted) {
    auto dir = tmp("qs_uq");
    auto p = dir / ".env";
    write_file(p, "FOO=old\n");
    ASSERT_TRUE(cppdotenv::set_key(p, "FOO", "new"));
    auto content = read_file(p);
    // Must not gain quotes.
    EXPECT_NE(content.find("FOO=new"), std::string::npos) << content;
    EXPECT_EQ(content.find("FOO=\""), std::string::npos) << content;
    fs::remove_all(dir);
}

TEST(QuoteStyle, PreservesExportPrefix) {
    auto dir = tmp("qs_ex");
    auto p = dir / ".env";
    write_file(p, "export FOO=\"old\"\n");
    ASSERT_TRUE(cppdotenv::set_key(p, "FOO", "new"));
    auto content = read_file(p);
    EXPECT_NE(content.find("export FOO=\"new\""), std::string::npos) << content;
    fs::remove_all(dir);
}

TEST(QuoteStyle, NewKeyUsesParameter) {
    auto dir = tmp("qs_new");
    auto p = dir / ".env";
    write_file(p, "EXISTING=keep\n");
    ASSERT_TRUE(cppdotenv::set_key(p, "FRESH", "hello", '\''));
    auto content = read_file(p);
    EXPECT_NE(content.find("FRESH='hello'"), std::string::npos) << content;
    fs::remove_all(dir);
}
