#ifndef __BISECTION_TEST_SUITE__HH__
#define __BISECTION_TEST_SUITE__HH__

#include <cmath>
#include <optional>
#include <cxxtest/TestSuite.h>
#include "flat_function.hh"
#include "power_function.hh"
#include "sin_function.hh"
#include "root_finder.hh"

class BisectionTestSuite : public CxxTest::TestSuite {
private:
    // bisection on [lower, upper]; with secondDerivBound it searches for all roots
    Answer<double> bisect(const AbstractFunction<double>& f, double lower, double upper,
                          std::optional<double> secondDerivBound = std::nullopt) {
        SolverOptions<double> o;
        o.method = Method::Bisection;
        o.lowerValue = lower;
        o.upperValue = upper;
        o.secondDerivBound = secondDerivBound;
        return RootFinder<double>(f, o).findRoots();
    }

public:
    // y = 1 has no root: no sign change, nothing returned
    void TestNoRoot(void) {
        FlatFunction<double> f(1.0);
        Answer<double> a = bisect(f, -1.0, 2.0);
        TS_ASSERT(!a.reachedTol);
        TS_ASSERT(a.roots.empty());
    }

    // y = 0: every point is a root, so the lower endpoint is returned at once
    void TestZeroFunction(void) {
        FlatFunction<double> f(0.0);
        Answer<double> a = bisect(f, -1.0, 2.0);
        TS_ASSERT(a.reachedTol);
        TS_ASSERT_EQUALS(a.roots.size(), 1u);
        TS_ASSERT_EQUALS(a.roots[0], -1.0);
        TS_ASSERT_EQUALS(a.numIter[0], 0);
    }

    // y = x^2 has root 0,
    // x^2 never changes sign so bisection cannot find it
    void TestSquare(void) {
        PowerFunction<double> f(1.0, 2.0, 0.0);
        Answer<double> a = bisect(f, -1.0, 2.0);
        TS_ASSERT(!a.reachedTol);
        TS_ASSERT(a.roots.empty());
    }

    // y = sin(x) has root pi on [3, 4]
    void TestSin(void) {
        SinFunction<double> f;
        Answer<double> a = bisect(f, 3.0, 4.0);
        TS_ASSERT(a.reachedTol);
        TS_ASSERT_EQUALS(a.roots.size(), 1u);
        TS_ASSERT_DELTA(a.roots[0], M_PI, 1.0e-3);
    }

    // y = sin(x) has roots 2pi, and 3pi on [1, 10]
    void TestSinMultipleRoots(void) {
        SinFunction<double> f;
        Answer<double> a = bisect(f, 1.0, 10.0, 1.0);
        TS_ASSERT(a.reachedTol);
        TS_ASSERT_EQUALS(a.roots.size(), 3u);
        TS_ASSERT_DELTA(a.roots[0], M_PI,       1.0e-2);
        TS_ASSERT_DELTA(a.roots[1], 2.0 * M_PI, 1.0e-2);
        TS_ASSERT_DELTA(a.roots[2], 3.0 * M_PI, 1.0e-2);
    }

    // sqrt(x) has root 0 at the domain edge.
    // Bisection can find it when 0 is an endpoint
    void TestSquareRoot(void) {
        PowerFunction<double> f(1.0, 0.5, 0.0);
        Answer<double> a = bisect(f, 0.0, 1.0);
        TS_ASSERT(a.reachedTol);
        TS_ASSERT_EQUALS(a.roots.size(), 1u);
        TS_ASSERT_EQUALS(a.roots[0], 0.0);
    }

};

#endif // __BISECTION_TEST_SUITE__HH__
