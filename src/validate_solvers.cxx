#pragma once
#include <vector>
#include <cmath>
#include "reactor.hxx"
#include "solvers.hxx"
#include "simulate.hxx"
using namespace std;

//**simulate_fixed(const std::string & solver, const State y0, const Params & p, const Scenario & sc, 
                                // double dt, long save_every = 0, std::vector<Row> * tradjectory = nullptr)

int main (int argc, char ** argv) { // run with cmd: file solver_name save_every D t_s t_end dt 
    Params p = make_params();
    State y0 = steady_state(p);

    Scenario sc = {stod(argv[3]), stod(argv[4]),  stod(argv[5])};

    double dt = stod(argv[6]);
    string solver = toLowerCase(argv[1]);
    long save_every = stol(argv[2]);
    vector<Row> traj();

    SimResult resultFinal = simulate_fixed(solver, y0, p, sc, dt, save_every, traj);
}