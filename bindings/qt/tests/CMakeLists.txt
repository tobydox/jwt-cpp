find_package(Qt6 6.5 REQUIRED COMPONENTS Test)

qt_add_executable(tst_jwtverifier tst_jwtverifier.cpp)

# JwtVerifier is the backing library created by qt_add_qml_module() in the
# parent CMakeLists.  It already carries jwt-cpp and Qt6::Core transitively.
target_link_libraries(tst_jwtverifier PRIVATE
    JwtVerifier
    Qt6::Test
)

include(CTest)
add_test(NAME tst_jwtverifier COMMAND tst_jwtverifier)
