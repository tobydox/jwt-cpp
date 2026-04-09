cmake_minimum_required(VERSION 3.16)
project(jwt-qt-tests LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Test)
find_package(jwt-cpp REQUIRED)

add_library(JwtVerifierLib STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../JwtVerifier.cpp
)
target_include_directories(JwtVerifierLib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/..)
target_link_libraries(JwtVerifierLib PUBLIC jwt-cpp::jwt-cpp Qt6::Core)

qt_add_executable(tst_jwtverifier
    tst_jwtverifier.cpp
)
target_link_libraries(tst_jwtverifier PRIVATE
    JwtVerifierLib
    Qt6::Core
    Qt6::Test
)

include(CTest)
add_test(NAME tst_jwtverifier COMMAND tst_jwtverifier)
