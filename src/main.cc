/**
 * @file main.cc
 * @brief Interactive command-line program for finding roots of a scalar function.
 *
 * The program asks for a function, its variable, a method and the method's parameters.
 * It then builds a RootFinder, prints any warnings, runs the solver and
 * prints the roots, the iteration counts and the convergence status.
 */

#include <iostream>
#include <stdexcept>
#include <vector>
#include <string>
#include <memory>
#include "registry_solver.hh"
#include "registry_function.hh"
#include "root_finder.hh"

/**
 * @brief Read the user's choices from standard input, solve, and print the result.
 * @return EXIT_SUCCESS on success, 1 if the input is invalid or the solver throws.
 */
int main(){

  try
  {
    std::string function;
    std::string variable;
    std::string method;

    SolverOptions<double> options;

    std::cout << "Please enter a function: ";
    std::getline(std::cin, function);          // reads the whole line, spaces included
    std::cout << "Please enter the variable: ";
    std::cin >> variable;

    RegistryFunction<double> functionRegistry(function, variable);
    std::shared_ptr<AbstractFunction<double>> userFunction = functionRegistry.getFunction();

    std::cout << "Please enter a root finding method: ";
    std::cin >> method;

    RegistrySolver<double> methodRegistry(method);
    options.method = methodRegistry.getMethod();
    options.update = methodRegistry.getUpdate();

    std::cout << "Please enter an epsilon value: ";
    if (!(std::cin >> options.epsilon))
    {
      throw std::invalid_argument("Invalid input");
    }


    if (options.method == Method::Bisection)
    {
      double lowerValue;
      double upperValue;
      double L;
      bool multipleRoots;

      std::cout << "Please enter lower and upper bounds: ";
      if (!(std::cin >> lowerValue >> upperValue))
      {
        throw std::invalid_argument("Invalid input");
      }
      options.lowerValue = lowerValue;
      options.upperValue = upperValue;

      std::cout << "Do you want to search for multiple roots (1 = yes, 0 = no): ";
      if (!(std::cin >> multipleRoots))
      {
        throw std::invalid_argument("Invalid input");
      }

      if (multipleRoots)
      {

        std::cout << "Please enter the second derivative magnitude bound (L): ";
        if (!(std::cin >> L))
        {
          throw std::invalid_argument("Invalid input");
        }

        options.secondDerivBound = L;
      }
    }
    else if (options.method == Method::FixedPoint)
    {
      double initalValue;
      int maxIter;
      bool aitken;

    std::cout<< "Please enter an initial guess: ";
    if (!(std::cin >> initalValue))
    {
      throw std::invalid_argument("Invalid input");
    }
    options.initialValue = initalValue;

    std::cout << "Please enter the maximum number of iterations: ";
    if (!(std::cin >> maxIter))
    {
      throw std::invalid_argument("Invalid input");
    }
      options.maxIter = maxIter;

    if (!options.update || options.update == Update::Picard)
    {
      double lambda;

      std::cout << "Please enter lambda: ";
      if (!(std::cin >> lambda))
      {
        throw std::invalid_argument("Invalid input");
      }
      options.lambda = lambda;
    }
    else if (options.update == Update::Chord)
    {
      double previousValue;

      std::cout << "Please enter a second guess: ";
      if (!(std::cin >> previousValue))
      {
        throw std::invalid_argument("Invalid input");
      }
      options.previousValue = previousValue;
    }
    std::cout << "Do you want to use Aitken acceleration (1 = yes, 0 = no): ";
    if (!(std::cin >> aitken))
    {
      throw std::invalid_argument("Invalid input");
    }
    options.aitken = aitken;
  }

    RootFinder<double> rootFinder(*userFunction, options);
    const std::vector<std::string>& warnings = rootFinder.getWarnings();

    for (int i = 0; i < warnings.size(); i++)
    {
      std::cout << "Warning: " << warnings[i] << std::endl;
    }

    Answer<double> answer = rootFinder.findRoots();

    if (answer.roots.empty())
    {
      std::cout << "No roots were found" << std::endl;
    }

    for (int i = 0; i < answer.roots.size(); i++)
    {
      std::cout << "Root: " << answer.roots[i] << std::endl;
      std::cout << "Number of iterations: " << answer.numIter[i] << std::endl;
    }

    if (!answer.reachedTol)
    {
      std::cout << "Warning: Tolerance not reached." << std::endl;
    }

    if (answer.convergenceStatus == Status::Converging)
    {
      std::cout << "Status: Converging" << std::endl;
    }
    else if (answer.convergenceStatus == Status::Diverging)
    {
      std::cout << "Status: Diverging" << std::endl;
    }
    else
    {
      std::cout << "Status: Inconclusive" << std::endl;
    }
  }

  catch (const std::exception& error)
  {
    std::cerr << error.what() << std::endl;
    return 1;
  }


  return EXIT_SUCCESS;
}
