#include <string>
#include <stdexcept>
#include "root_finder.hh"
#include "fixed_point_solver.hh"
#include "picard_operator.hh"
#include "newton_operator.hh"
#include "chord_operator.hh"
#include "aitken_operator.hh"
#include "bisection_solver.hh"

/* -------------------------------------------------------------------------- */
template <typename T>
RootFinder<T>::RootFinder(const AbstractFunction<T>& function, const SolverOptions<T>& options) :
    function(function)
{
    if (options.epsilon <= 0.0) {
        throw std::invalid_argument("Solver needs positive 'epsilon'.");
    }
    // Bisection method checks
    if (options.method == Method::Bisection) {
        // errors
        if (!(options.lowerValue && options.upperValue))
            throw std::invalid_argument("Bisection method needs both input arguments 'lowerValue' and 'upperValue'.");
        if (!(options.lowerValue < options.upperValue)) {
            throw std::invalid_argument("Bisection method needs 'lowerValue' less than 'upperValue'.");
        }
        if (options.secondDerivBound && *options.secondDerivBound < T{0})
            throw std::invalid_argument("'secondDerivBound' must be nonnegative.");
        // warnings
        if (options.update || options.initialValue || options.maxIter || options.aitken) {
            warnings.push_back("'update'/'initialValue'/'maxIter'/'aitken' only apply to fixed-point; ignored.");
        }
        // TODO: construct the operator and solver
        rootIntervalOp = std::make_unique<RootIntervalOperator<T>>(*options.lowerValue, *options.upperValue);
        bisectionOp = std::make_unique<MidpointBisectionOperator<T>>();
        solver = std::make_unique<BisectionSolver<T>>(function, *options.lowerValue, *options.upperValue,
                                                      *rootIntervalOp, *bisectionOp, options.epsilon,
                                                      options.secondDerivBound);
    }
    // Fixed-point method checks
    else if (options.method == Method::FixedPoint) {
        // general errors
        if (!options.initialValue)
            throw std::invalid_argument("Fixed-point methods need input argument 'initialValue'.");
        if (options.maxIter && options.maxIter < 1)
            throw std::invalid_argument("Fixed-point methods need 'maxIter' at least 1.");
        // general warnings
        if (options.lowerValue || options.upperValue || options.secondDerivBound) {
            warnings.push_back("'lowerValue'/'upperValue'/'secondDerivBound' only apply to bisection; ignored.");
        }

        // Picard checks
        if (!options.update || options.update == Update::Picard) { // default is Picard
            // errors
            if (options.lambda && options.lambda == T{0}) {
                throw std::invalid_argument("Picard needs nonzero 'lambda'.");
            }
            // construct the operator
            fixedPointOp.push_back(std::make_unique<PicardOperator<T>>(options.lambda.value_or(T{1})));
        }
        else if (options.update == Update::Newton) {
            // construct the operator
            fixedPointOp.push_back(std::make_unique<NewtonOperator<T>>());
        }
        // Chord checks
        else if (options.update == Update::Chord) {
            // errors
            if (!options.previousValue)
                throw std::invalid_argument("Chord needs input arguments 'previousValue'.");
            if (options.initialValue == options.previousValue)
                throw std::invalid_argument("Chord needs 'previousValue' different from 'initialValue'.");
            // construct the operator
            fixedPointOp.push_back(std::make_unique<ChordOperator<T>>(*options.previousValue));
        }
        else {
            throw std::invalid_argument("Unknown update. Choose from 'Picard'/'Newton'/'Chord'.");
        }
        // aitken can wrap any of the fixed point operators declared above
        if (options.aitken.value_or(false)) {
            fixedPointOp.push_back(std::make_unique<AitkenOperator<T>>(*fixedPointOp.back()));
        }
        // construct the solver (uses the last operator in the list)
        solver = std::make_unique<FixedPointSolver<T>>(function, *options.initialValue, *fixedPointOp.back(),
                                                       options.epsilon, options.maxIter.value_or(500));
    }
    else {
        throw std::invalid_argument("Unknown method. Choose from 'Bisection'/'FixedPoint'.");
    }
    // warnings
    if ((options.method != Method::FixedPoint || options.update.value_or(Update::Picard) != Update::Picard) && options.lambda) {
        warnings.push_back("'lambda' only applies to Picard; ignored.");
    }
    if ((options.method != Method::FixedPoint || options.update != Update::Chord) && options.previousValue) {
        warnings.push_back("'previousValue' only applies to chord; ignored.");
    }
}

/* -------------------------------------------------------------------------- */
template <typename T>
Answer<T> RootFinder<T>::findRoots() {
    if (!solver) {
        throw std::logic_error("No solver was constructed for the chosen method.");
    }
    return solver->solveEquation();
}

/* -------------------------------------------------------------------------- */
template <typename T>
const std::vector<std::string>& RootFinder<T>::getWarnings() const {
    return warnings;
}

/* -------------------------------------------------------------------------- */
template class RootFinder<float>;
template class RootFinder<double>;