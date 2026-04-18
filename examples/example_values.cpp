// Read .env values into a map without touching the process environment.

#include <iostream>

#include "cppdotenv/dotenv.hpp"

int main(int argc, char** argv) {
    std::string path = argc > 1 ? argv[1] : ".env";
    auto values = cppdotenv::dotenv_values(path);
    if (values.empty()) {
        std::cerr << "no values parsed from " << path << "\n";
        return 1;
    }
    for (const auto& [k, v] : values) {
        std::cout << k << "=" << v << "\n";
    }
    return 0;
}
