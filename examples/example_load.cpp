// Load a nearby .env file into the process environment, then read values
// via std::getenv like any other env var.

#include <cstdlib>
#include <iostream>

#include "cppdotenv/dotenv.hpp"

int main() {
    auto path = cppdotenv::auto_load_dotenv();
    if (path.empty()) {
        std::cerr << "no .env found\n";
        return 1;
    }
    std::cout << "loaded: " << path << "\n";

    if (const char* db = std::getenv("DATABASE_URL")) {
        std::cout << "DATABASE_URL=" << db << "\n";
    }
    return 0;
}
