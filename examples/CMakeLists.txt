add_executable(example_load example_load.cpp)
target_link_libraries(example_load PRIVATE cppdotenv::cppdotenv)

add_executable(example_values example_values.cpp)
target_link_libraries(example_values PRIVATE cppdotenv::cppdotenv)
