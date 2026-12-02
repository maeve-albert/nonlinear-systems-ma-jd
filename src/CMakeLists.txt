
cmake_minimum_required (VERSION 3.10)
project (Project)

find_package(SymEngine REQUIRED)
find_package(Eigen3 REQUIRED NO_MODULE)

add_executable(main
        main.cc
        abstract_function.cc
        parsed_function.cc
        flat_function.cc
        square_function.cc
        cube_function.cc
        sin_function.cc
        bisection_operator.cc
        midpoint_bisection_operator.cc
        abstract_fixed_point_operator.cc
        picard_operator.cc
        newton_operator.cc
        chord_operator.cc
        root_interval_operator.cc
        abstract_solver.cc
        bisection_solver.cc
        fixed_point_solver.cc
        aitken_solver.cc
        chord_solver.cc
        registry_function.cc
        registry_solver.cc
        run_sorter.cc
)

target_include_directories(main PRIVATE ${SYMENGINE_INCLUDE_DIRS})
target_link_libraries(main PRIVATE ${SYMENGINE_LIBRARIES} Eigen3::Eigen)
