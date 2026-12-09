cmake_minimum_required(VERSION 4.3)
project(nonlinear_systems_ma_jd)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SymEngine REQUIRED)
find_package(Eigen3 REQUIRED NO_MODULE)
find_package(CxxTest REQUIRED)

# Sources shared by the main program and the tests (everything except main.cc)
set(CORE_SOURCES
        src/abstract_fixed_point_operator.cc
        src/abstract_function.cc
        src/abstract_solver.cc
        src/aitken_operator.cc
        src/bisection_solver.cc
        src/chord_operator.cc
        src/fixed_point_solver.cc
        src/flat_function.cc
        src/midpoint_bisection_operator.cc
        src/newton_operator.cc
        src/parsed_function.cc
        src/picard_operator.cc
        src/power_function.cc
        src/registry_function.cc
        src/registry_solver.cc
        src/root_finder.cc
        src/root_interval_operator.cc
        src/sin_function.cc
)

# Main program
add_executable(nonlinear_systems_ma_jd src/main.cc ${CORE_SOURCES})
target_include_directories(nonlinear_systems_ma_jd PRIVATE
        ${CMAKE_SOURCE_DIR}/src ${SYMENGINE_INCLUDE_DIRS} ${CXXTEST_INCLUDE_DIR})
target_link_libraries(nonlinear_systems_ma_jd PRIVATE ${SYMENGINE_LIBRARIES} Eigen3::Eigen)

# CxxTest runner, generated from the suite headers
find_program(CXXTESTGEN cxxtestgen HINTS /opt/homebrew/bin REQUIRED)

set(TEST_HEADERS
        ${CMAKE_SOURCE_DIR}/tests/FixedPointTestSuite.hh
        ${CMAKE_SOURCE_DIR}/tests/BisectionTestSuite.hh
)
set(TEST_RUNNER ${CMAKE_BINARY_DIR}/cxxtest_runner.cpp)

add_custom_command(
        OUTPUT  ${TEST_RUNNER}
        COMMAND ${CXXTESTGEN} --error-printer -o ${TEST_RUNNER} ${TEST_HEADERS}
        DEPENDS ${TEST_HEADERS}
)

# Separate test executable
add_executable(nonlinear_systems_tests ${TEST_RUNNER} ${CORE_SOURCES})
target_include_directories(nonlinear_systems_tests PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/tests
        ${SYMENGINE_INCLUDE_DIRS}
        ${CXXTEST_INCLUDE_DIR})
target_link_libraries(nonlinear_systems_tests PRIVATE ${SYMENGINE_LIBRARIES} Eigen3::Eigen)

enable_testing()
add_test(NAME nonlinear_systems_tests COMMAND nonlinear_systems_tests)