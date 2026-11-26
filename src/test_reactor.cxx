#include <iostream>
#include <cmath>
#include <string>
#include "reactor.hxx"
using namespace std;

// Test helper var, running count of failed checks
static int failures = 0;

/**
 * @brief Method compares a computed value to an expected one, prints PASS/FAIL, and increments failed checks
 * 
 * @param name What is being tested
 * @param got Value from code
 * @param want Expected value
 * @param tol tolerance level for comparison
 */
static void check(const string& name, double got, double want, double tol) {
    bool ok = fabs(got - want) <= tol; // only true if got within tol of want
    cout << (ok ? "PASS " : "FAIL ") << name << " (got " << got << ", want " << want << ")\n";
    if (!ok) failures++; // inc failures if check FAILS
}


int main () {
    Params p = make_params(); // getting struct of all rxr parameters

    // TEST -> do initial temps match the values from paper? 
    cout << "Tl_0 = " << p.Tl_0 << ", want 590.09\n";
    cout << "Tc_0 = " << p.Tc_0 << ", want 576.62\n";
    cout << "Tf_0 = " << p.Tf_0 << ", want 951.81\n"; 


    // TEST -> checking that at steadt state, w/ no reactivity input D, every rate should be 0;
    Scenario none = {0.0, 1.0, 500.0};
    State y = steady_state(p);

    State dydt;
    dydt.fill(999.0); // seeing if compute_rates skips a slot
    compute_rates(0.0, y, p, none, dydt);

    int bad_rates = 0;
    for (int i = 0; i < 11; i++) {
        if (dydt[i] > 1e-9 || dydt[i] < -1e-9) { // adding up rates that are outside where they should be for steady state rxr
            bad_rates++;
        }
    }

    cout << "\nRates not near zero: " << bad_rates << endl;
    cout  << (bad_rates == 0 ? "Test 2 Pass\n" : "Test 2 Fail\n") << endl;

    // TEST -> testing reactivity input works
    Scenario step = {0.1, 1.0, 500.0}; // scenario w/ a $0.1 step that switches on at t = 1 sec
    dydt.fill(999.0); // same as before
    compute_rates(2.0, y, p, step, dydt); // compute rates at t = 2 secsm right after step swicthed on
    cout << "dn after step = " << dydt[n_idx] << ", want 6.502\n"; // enough time to change n_r
    cout << "dTf after step = " << dydt[Tf_idx] << ", want 0\n"; // not enough time t change T_f

    return 0;
}