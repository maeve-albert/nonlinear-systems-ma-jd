cmake_minimum_required(VERSION 4.3)
project(nonlinear_systems_ma_jd)

set(CMAKE_CXX_STANDARD 14)

include_directories(src)

find_package(SymEngine REQUIRED)
find_package(Eigen3 REQUIRED NO_MODULE)

add_executable(nonlinear_systems_ma_jd
        src/abstract_fixed_point_operator.cc
        src/abstract_fixed_point_operator.hh
        src/abstract_function.cc
        src/abstract_function.hh
        src/abstract_solver.cc
        src/abstract_solver.hh
        src/aitken_solver.cc
        src/aitken_solver.hh
        src/bisection_operator.cc
        src/bisection_operator.hh
        src/bisection_solver.cc
        src/bisection_solver.hh
        src/chord_operator.cc
        src/chord_operator.hh
        src/chord_solver.cc
        src/chord_solver.hh
        src/cube_function.cc
        src/cube_function.hh
        src/fixed_point_solver.cc
        src/fixed_point_solver.hh
        src/flat_function.cc
        src/flat_function.hh
        src/main.cc
        src/midpoint_bisection_operator.cc
        src/midpoint_bisection_operator.hh
        src/newton_operator.cc
        src/newton_operator.hh
        src/parsed_function.cc
        src/parsed_function.hh
        src/picard_operator.cc
        src/picard_operator.hh
        src/registry_function.cc
        src/registry_function.hh
        src/registry_solver.cc
        src/registry_solver.hh
        src/root_interval_operator.cc
        src/root_interval_operator.hh
        src/run_sorter.cc
        src/run_sorter.hh
        src/sin_function.cc
        src/sin_function.hh
        src/square_function.cc
        src/square_function.hh)

target_include_directories(nonlinear_systems_ma_jd PRIVATE ${SYMENGINE_INCLUDE_DIRS})
target_link_libraries(nonlinear_systems_ma_jd PRIVATE ${SYMENGINE_LIBRARIES} Eigen3::Eigen)