cmake_minimum_required(VERSION 3.16)
project(jwt-qml-example LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Qml Quick QuickControls2)

# Locate jwt-cpp
find_package(jwt-cpp REQUIRED)

# Build the verifier helper library (re-used from the plugin)
add_library(JwtVerifierLib STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../JwtVerifier.cpp
)
target_include_directories(JwtVerifierLib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/..)
target_link_libraries(JwtVerifierLib PUBLIC jwt-cpp::jwt-cpp Qt6::Core)

# The QML plugin
qt6_add_qml_module(JwtPlugin
    URI Jwt
    VERSION 1.0
    OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/Jwt"
    SOURCES
        ${CMAKE_CURRENT_SOURCE_DIR}/../plugin/JwtQmlPlugin.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../plugin/JwtQmlPlugin.h
    QML_FILES
        Main.qml
    SINGLETON_TYPES
        JwtVerifier
)
target_link_libraries(JwtPlugin PRIVATE JwtVerifierLib Qt6::Qml Qt6::Core)

qt_add_executable(jwt_qml_example
    main.cpp
)
target_link_libraries(jwt_qml_example PRIVATE
    Qt6::Core Qt6::Qml Qt6::Quick Qt6::QuickControls2
    JwtPlugin
)
