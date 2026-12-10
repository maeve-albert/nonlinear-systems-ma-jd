#ifndef __FIXED_POINT_TEST_SUITE__HH__
#define __FIXED_POINT_TEST_SUITE__HH__

#include <cmath>
#include <stdexcept>
#include <cxxtest/TestSuite.h>
#include "flat_function.hh"
#include "power_function.hh"
#include "sin_function.hh"
#include "root_finder.hh"

class FixedPointTestSuite : public CxxTest::TestSuite {
private:
    const Update updates[3] = {Update::Picard, Update::Newton, Update::Chord};

    SolverOptions<double> options(Update update, double x0, double lambda = 1.0) {
        SolverOptions<double> o;
        o.method = Method::FixedPoint;
        o.update = update;
        o.initialValue = x0;
        o.maxIter = 10000;
        if (update == Update::Picard) o.lambda = lambda;
        if (update == Update::Chord)  o.previousValue = x0 + 0.1;
        return o;
    }

    // true only if the method finished without throwing and reached tol
    bool findsRoot(const AbstractFunction<double>& f, Update update, double x0, double& root) {
        try {
            Answer<double> a = RootFinder<double>(f, options(update, x0)).findRoots();
            root = a.roots[0];
            return a.reachedTol;
        } catch (const std::domain_error&) {
            return false;
        }
    }

    // every method must reach tol, and all roots must be within delta of expected
    void checkAllAgree(const AbstractFunction<double>& f, double x0, double lambda,
                       double expected, double delta) {
        for (Update u : updates) {
            Answer<double> a = RootFinder<double>(f, options(u, x0, lambda)).findRoots();
            TS_ASSERT(a.reachedTol);
            TS_ASSERT_DELTA(a.roots[0], expected, delta);
        }
    }

public:
    // y = 1 has no root
    void TestNoRootAllMethods(void) {
        FlatFunction<double> f(1.0);
        for (Update u : updates) {
            double root;
            TS_ASSERT(!findsRoot(f, u, 0.0, root));
        }
    }

    // y = 0 every point is a root
    void TestZeroFunctionAllMethods(void) {
        FlatFunction<double> f(0.0);
        for (Update u : updates) {
            double root = 0.0;
            TS_ASSERT(findsRoot(f, u, 0.7, root));
            TS_ASSERT_EQUALS(root, 0.7); // should return the start value
        }
    }

    // y = x^2 has root 0
    void TestSquareAllMethods(void) {
        PowerFunction<double> f(1.0, 2.0, 0.0);
        checkAllAgree(f, 0.5, 1.0, 0.0, 1.0e-3);
    }

    // y = sin(x) has root pi in neighbourhood of 3
    void TestSinAllMethods(void) {
        SinFunction<double> f;
        checkAllAgree(f, 3.0, -0.5, M_PI, 1.0e-3);
    }

    // y = sqrt(x) has root 0 at the domain edge
    // Newton flips x -> -x and Picard/Chord step into x < 0 (NaN)
    void TestSquareRootNoMethodConverges(void) {
        PowerFunction<double> f(1.0, 0.5, 0.0);
        for (Update u : updates) {
            double root;
            TS_ASSERT(!findsRoot(f, u, 0.5, root));
        }
    }

    void TestAitkenFasterThanPicard(void) {
        PowerFunction<double> f(1.0, 2.0, -2.0);
        SolverOptions<double> picard;
        picard.method = Method::FixedPoint;
        picard.initialValue = 2.0;
        picard.lambda = 0.2;
        SolverOptions<double> aitken = picard;
        aitken.aitken = true;

        int plain = RootFinder<double>(f, picard).findRoots().numIter[0];
        int accel = RootFinder<double>(f, aitken).findRoots().numIter[0];
        TS_ASSERT_LESS_THAN(accel, plain);
    }

    void TestAitkenFasterThanNewton(void) {
        PowerFunction<double> f(1.0, 2.0, -2.0);
        SolverOptions<double> newton;
        newton.method = Method::FixedPoint;
        newton.update = Update::Newton;
        newton.initialValue = 2.0;
        SolverOptions<double> aitken = newton;
        aitken.aitken = true;

        int plain = RootFinder<double>(f, newton).findRoots().numIter[0];
        int accel = RootFinder<double>(f, aitken).findRoots().numIter[0];
        TS_ASSERT_LESS_THAN(accel, plain);
    }

    void TestAitkenFasterThanChord(void) {
        PowerFunction<double> f(1.0, 2.0, -2.0);
        SolverOptions<double> chord;
        chord.method = Method::FixedPoint;
        chord.update = Update::Chord;
        chord.initialValue = 2.0;
        chord.previousValue = 1.5;
        SolverOptions<double> aitken = chord;
        aitken.aitken = true;

        int plain = RootFinder<double>(f, chord).findRoots().numIter[0];
        int accel = RootFinder<double>(f, aitken).findRoots().numIter[0];
        TS_ASSERT_LESS_THAN(accel, plain);
    }
};

#endif // __FIXED_POINT_TEST_SUITE__HH__
