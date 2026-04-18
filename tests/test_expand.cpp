#include <gtest/gtest.h>
#include <sstream>

#include "cppdotenv/dotenv.hpp"

namespace {

cppdotenv::Dict parse(const std::string& text) {
    std::istringstream is(text);
    return cppdotenv::parse_stream(is, /*interpolate=*/true, /*use_process_env=*/false);
}

}  // namespace

TEST(Expand, BraceReference) {
    auto d = parse("A=hello\nB=${A} world\n");
    EXPECT_EQ(d["B"], "hello world");
}

TEST(Expand, BareReference) {
    auto d = parse("A=hello\nB=$A-world\n");
    EXPECT_EQ(d["B"], "hello-world");
}

TEST(Expand, MissingRefBecomesEmpty) {
    auto d = parse("B=[${MISSING}]\n");
    EXPECT_EQ(d["B"], "[]");
}

TEST(Expand, DefaultFallbackColonDash) {
    auto d = parse("B=${MISSING:-fallback}\n");
    EXPECT_EQ(d["B"], "fallback");
}

TEST(Expand, DefaultFallbackDash) {
    auto d = parse("B=${MISSING-fallback}\n");
    EXPECT_EQ(d["B"], "fallback");
}

TEST(Expand, EscapedDollarNotExpanded) {
    auto d = parse("A=hello\nB=\\$A\n");
    EXPECT_EQ(d["B"], "$A");
}

TEST(Expand, ChainedReferences) {
    auto d = parse("A=one\nB=${A}-two\nC=${B}-three\n");
    EXPECT_EQ(d["C"], "one-two-three");
}

TEST(Expand, DollarWithNoIdentifierIsLiteral) {
    auto d = parse("A=price $ today\n");
    EXPECT_EQ(d["A"], "price $ today");
}
