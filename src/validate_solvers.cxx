#include <vector>
#include <cmath>
#include "reactor.hxx"
#include "solvers.hxx"
#include "simulate.hxx"
using namespace std;

//**simulate_fixed(const std::string & solver, const State y0, const Params & p, const Scenario & sc, 
                                // double dt, long save_every = 0, std::vector<Row> * tradjectory = nullptr)

// run with cmd: file solver_name D t_s t_end dt  save_every*optional [note]*optional
              // 1    2           3 4   5     6   7                   8
int main (int argc, char ** argv) { 

    if (argc < 6) {
        cerr << "Usage: <executable> <solver_name> <reactivity> <time_reactivity> <time_end> <record_interval>*optional [note]*optional" << endl;
        return 1;
    }

    Params p = make_params();
    State y0 = steady_state(p);

    Scenario sc = {stod(argv[3]), stod(argv[4]),  stod(argv[5])};

    double dt = stod(argv[6]);
    string solver = toLowerCase(argv[1]);
    long save_every = stol(argv[2]);
    vector<Row> traj;

    SimResult resultFinal = simulate_fixed(solver, y0, p, sc, dt, save_every, &traj);
}