#pragma once
#include <vector>
#include <cmath>
#include "reactor.hxx"
#include "solvers.hxx"
#include <string>
#include <stdexcept>

struct Row {
    double t;
    State y;
}; // One saved traj pt

struct SimResult {
    State final_state;
    long n_steps;
};

// --- fixed step simulation for one rxr --- //
/**
 * @brief fixed step simulation for one rxr in a given scenario
 * 
 * @param solver The name of solver to use {euler, rk4} input by user
 * @param y0 Starting state of the rxr prior to simulation 
 * @param p Parameters of the reactor (physical and derived constants)
 * @param sc Input scenario of the rxr {reactivity input, when, how long to run for}
 * @param dt Timestep for solver
 * @param save_every If want to save tradjectory, how many steps between saves
 * @param tradjectory If chosen, vector to save trajectory state values to, nullptr by default
 * 
 * @return SimResult {final rxr state, number of steps taken by solver}
 */
inline SimResult simulate_fixed(const std::string & solver, const State y0, const Params & p, const Scenario & sc, 
                                double dt, long save_every = 0, std::vector<Row> * tradjectory = nullptr) {

    // fetching correct solver step function, & throwing if solver is invalid
    StepFn step = get_fixed_solver(solver);
    if (step == nullptr) throw std::invalid_argument("unknown solver: " + solver);

    if (dt <= 0) {
        std::cerr << "Error: invalid time step <dt> " << dt << " [must be positive]" << std::endl;
        return {1, 1};
    } else if (sc.t_end <= 0) {
        std::cerr << "Error: invalid end time <t_end>: " << sc.t_end << " [must be positive]" << std::endl;
        return {1, 1};
    } else if (save_every < 0) {
        std::cerr << "Error: invalid record interval <save_every>: " << save_every << " [must be positive]" << std::endl;
        return {1, 1};
    }

    long n_steps = std::llround(sc.t_end / dt);

    State y = y0;

    for (long k = 0; k <= n_steps; k++) {
        double t = k * dt;

        if (tradjectory != nullptr && save_every > 0 && k % save_every == 0) {
            Row new_row = {t, y};
            tradjectory->push_back(new_row);
        }

        if (k < n_steps) {
            y = step(t, y, dt, p, sc);
        }
        
    }

    return {y, n_steps};
    }


    // --- adaptive step simulation for one rxr --- //
    // ** NEED TO IMPLEMENT STILL **


    // --- dispatcher to choose function based on user spec solver method  --- //
    // ** NEED TO IMPLEMENT STILL **