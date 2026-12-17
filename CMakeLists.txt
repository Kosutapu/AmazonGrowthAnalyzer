
cmake_minimum_required(VERSION 3.20)

project(AmazonGrowthAnalyzer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Dependensi
find_package(nlohmann_json CONFIG REQUIRED)
find_package(fmt CONFIG REQUIRED)
find_package(expresscpp CONFIG REQUIRED)

# Backend beserta seluruh ADT
add_executable(
    web_server
    server.cpp
    Dashboard.cpp
    ModelPertumbuhan.cpp
    Produk.cpp
    Kategori.cpp
    Pangkat.cpp
)

# Menghubungkan library
target_link_libraries(
    web_server
    PRIVATE
    expresscpp::expresscpp
    fmt::fmt
    nlohmann_json::nlohmann_json
)
