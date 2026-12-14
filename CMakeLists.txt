cmake_minimum_required(VERSION 3.16)
project(CakeShopSimulation LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(cake_shop
    src/main.cpp
    src/calculate_profit.cpp
    src/validate_distribution.cpp
    src/sample_demand.cpp
    src/simulate.cpp
    src/best_quantity.cpp
)
target_include_directories(cake_shop PRIVATE src)
