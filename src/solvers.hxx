#pragma once
#include "reactor.hxx"
#include "misc_utils.hpp"

// Setting a shared signature for the setp functions
using StepFn = State (*)(double, const State&, double, const Params&, const Scenario&);

// --- function to fetch user spec step function/explicit solver --- //
inline StepFn get_fixed_solver(const std::string & name) {
    std::string name_lower = toLowerCase(name);
    if (name_lower == "euler") {return euler_step;}
    else if (name_lower == "rk4") {cerr << "rk4 not implemented yet. -> defaulted to euler"; return euler_step;} // will change when implement rk4
    else {cerr << "unknown solver. -> defaulted to euler"; return euler_step;}
}

// --- EULER INTEGRATION --- explicit solver --- //
inline State euler_step(double t, const State & y, double dt, const Params & p, const Scenario & sc) {
    State dydt; // init state instance to store rates

    compute_rates(t, y, p, sc, dydt); // computing rates to use in stepping rxr dt step forward in time

    State y_new;

    for (int i = 0; i <= 10; i++) {
        y_new[i] = y[i] + dydt[i] * dt;
    }

    return y_new;
}