#include <gtest/gtest.h>
#include <sstream>

#include "cppdotenv/dotenv.hpp"

namespace {

cppdotenv::Dict parse(const std::string& text, bool interpolate = true) {
    std::istringstream is(text);
    return cppdotenv::parse_stream(is, interpolate, /*use_process_env=*/false);
}

}  // namespace

TEST(Parse, BasicKeyValue) {
    auto d = parse("FOO=bar\nBAZ=qux\n");
    EXPECT_EQ(d["FOO"], "bar");
    EXPECT_EQ(d["BAZ"], "qux");
}

TEST(Parse, IgnoresBlankAndComments) {
    auto d = parse("# a comment\n\nFOO=bar\n  # indented comment\nBAZ=qux\n");
    EXPECT_EQ(d.size(), 2u);
    EXPECT_EQ(d["FOO"], "bar");
    EXPECT_EQ(d["BAZ"], "qux");
}

TEST(Parse, ExportPrefix) {
    auto d = parse("export FOO=bar\n");
    EXPECT_EQ(d["FOO"], "bar");
}

TEST(Parse, DoubleQuoted) {
    auto d = parse("FOO=\"hello world\"\n");
    EXPECT_EQ(d["FOO"], "hello world");
}

TEST(Parse, DoubleQuotedEscapes) {
    auto d = parse("FOO=\"line1\\nline2\\t!\"\n");
    EXPECT_EQ(d["FOO"], "line1\nline2\t!");
}

TEST(Parse, SingleQuotedNoExpand) {
    auto d = parse("BASE=world\nFOO='hello $BASE'\n");
    EXPECT_EQ(d["FOO"], "hello $BASE");
}

TEST(Parse, DoubleQuotedExpand) {
    auto d = parse("BASE=world\nFOO=\"hello $BASE\"\n");
    EXPECT_EQ(d["FOO"], "hello world");
}

TEST(Parse, InlineCommentStrippedFromUnquoted) {
    auto d = parse("FOO=bar # trailing\n");
    EXPECT_EQ(d["FOO"], "bar");
}

TEST(Parse, HashInsideQuotesPreserved) {
    auto d = parse("FOO=\"bar # not a comment\"\n");
    EXPECT_EQ(d["FOO"], "bar # not a comment");
}

TEST(Parse, MultilineDoubleQuoted) {
    auto d = parse("FOO=\"line1\nline2\"\nBAR=baz\n");
    EXPECT_EQ(d["FOO"], "line1\nline2");
    EXPECT_EQ(d["BAR"], "baz");
}

TEST(Parse, EmptyValue) {
    auto d = parse("FOO=\n");
    EXPECT_EQ(d.count("FOO"), 1u);
    EXPECT_EQ(d["FOO"], "");
}

TEST(Parse, LaterKeyOverrides) {
    auto d = parse("FOO=1\nFOO=2\n");
    EXPECT_EQ(d["FOO"], "2");
}
