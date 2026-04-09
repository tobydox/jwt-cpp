cmake_minimum_required(VERSION 3.16)

# ---------------------------------------------------------------------------
# jwt-cpp Qt6 / QML bindings
# ---------------------------------------------------------------------------
# Included from the root CMakeLists.txt when JWT_CPP_ENABLE_QT_QML=ON.
# Can also be built standalone:
#
#   cmake -S bindings/qt -B build-qt \
#         -DCMAKE_PREFIX_PATH=/path/to/Qt/6.5/gcc_64 \
#         -Djwt-cpp_DIR=/path/to/jwt-cpp/install/cmake
#
# Requires Qt 6.5+ for fully automatic type registration via QML_ELEMENT /
# QML_SINGLETON (no hand-written plugin boilerplate needed).
# ---------------------------------------------------------------------------

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Qml)
qt_standard_project_setup(REQUIRES 6.5)

# ---------------------------------------------------------------------------
# Resolve jwt-cpp when built standalone
# ---------------------------------------------------------------------------
if(NOT TARGET jwt-cpp::jwt-cpp)
    find_package(jwt-cpp REQUIRED)
endif()

# ---------------------------------------------------------------------------
# JwtVerifier – QML module (backing library + auto-generated plugin)
# ---------------------------------------------------------------------------
# qt_add_qml_module creates two targets automatically:
#   JwtVerifier        – static backing library  (link from C++ tests / apps)
#   JwtVerifierplugin  – MODULE .so loaded by the QML engine at runtime
#
# Type registration is driven entirely by the QML_ELEMENT + QML_SINGLETON
# macros in JwtVerifier.h – no hand-written plugin class is needed.
qt_add_qml_module(JwtVerifier
    URI Jwt
    VERSION 1.0
    SOURCES
        JwtVerifier.cpp
        JwtVerifier.h
)
target_link_libraries(JwtVerifier PUBLIC jwt-cpp::jwt-cpp Qt6::Core Qt6::Qml)

# ---------------------------------------------------------------------------
# Optional sub-targets
# ---------------------------------------------------------------------------
option(JWT_QT_BUILD_EXAMPLE "Build the QML example application" ON)
option(JWT_QT_BUILD_TESTS   "Build the Qt Test automated tests"  ON)

if(JWT_QT_BUILD_EXAMPLE)
    add_subdirectory(example)
endif()

if(JWT_QT_BUILD_TESTS)
    add_subdirectory(tests)
endif()
