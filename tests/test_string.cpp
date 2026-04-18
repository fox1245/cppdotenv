#include <gtest/gtest.h>

#include "cppdotenv/dotenv.hpp"

TEST(FromString, ParsesDirectly) {
    auto d = cppdotenv::dotenv_values_from_string(
        "NAME=cppdotenv\nGREETING=\"hello ${NAME}\"\n",
        /*interpolate=*/true,
        /*use_process_env=*/false);
    EXPECT_EQ(d["NAME"], "cppdotenv");
    EXPECT_EQ(d["GREETING"], "hello cppdotenv");
}

TEST(FromString, NoInterpolation) {
    auto d = cppdotenv::dotenv_values_from_string(
        "NAME=x\nRAW=\"$NAME\"\n",
        /*interpolate=*/false,
        /*use_process_env=*/false);
    EXPECT_EQ(d["RAW"], "$NAME");
}
