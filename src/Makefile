
CXXFLAGS=-g -Wall
CC_FILES     = abstract_function.cc parsed_function.cc flat_function.cc square_function.cc cube_function.cc sin_function.cc bisection_operator.cc midpoint_bisection_operator.cc abstract_fixed_point_operator.cc picard_operator.cc newton_operator.cc chord_operator.cc root_interval_operator.cc abstract_solver.cc bisection_solver.cc fixed_point_solver.cc aitken_solver.cc chord_solver.cc registry_function.cc registry_solver.cc run_sorter.cc
OBJ_FILES    = abstract_function.o parsed_function.o flat_function.o square_function.o cube_function.o sin_function.o bisection_operator.o midpoint_bisection_operator.o abstract_fixed_point_operator.o picard_operator.o newton_operator.o chord_operator.o root_interval_operator.o abstract_solver.o bisection_solver.o fixed_point_solver.o aitken_solver.o chord_solver.o registry_function.o registry_solver.o run_sorter.o
HEADER_FILES = abstract_function.hh parsed_function.hh flat_function.hh square_function.hh cube_function.hh sin_function.hh bisection_operator.hh midpoint_bisection_operator.hh abstract_fixed_point_operator.hh picard_operator.hh newton_operator.hh chord_operator.hh root_interval_operator.hh abstract_solver.hh bisection_solver.hh fixed_point_solver.hh aitken_solver.hh chord_solver.hh registry_function.hh registry_solver.hh run_sorter.hh

EXEC=main

$(EXEC): $(OBJ_FILES) main.o
	g++ -g $(OBJ_FILES) main.o -o $@

.o: $(HEADER_FILES)
	g++ -c $(CXXFLAGS) $^ -o $@

clean:
	rm -f *.o *~ $(EXEC)

