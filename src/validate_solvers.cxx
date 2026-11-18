#include <vector>
#include <cmath>
#include <chrono>
#include <iostream>
#include <exception>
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
        cerr << "Usage: <executable> <solver_name> <reactivity> <time_reactivity> <time_end> <time_step> <record_interval>*optional [note]*optional" << endl;
        return 1;
    }

    // setting rxr model to steady state in preparation for starting simulation w/ user spec config
    Params p = make_params();
    State y0 = steady_state(p);

    // solver from argv, set to lower case from misc_utils.hxx
    string solver = toLowerCase(argv[1]);

    // setting values of scenario {D, t_s, t_end} from cmd args 3, 4, and 5 from argv (and casting to doubles from strings)
    Scenario sc = {stod(argv[2]), stod(argv[3]),  stod(argv[4])};

    // time step dt from argv
    double dt = stod(argv[5]);

    // getting save every if present 
    long save_every;
    if (argc >= 7) {
        double save_every = stod(argv[6]);

        if (save_every < 0) {
            cerr << "Error: record interval <save_every>: " << save_every << " [must be positive]" << endl;
            return 1;
        }

        save_every = max(1ll, llround(save_every / dt)); // converting from user input seconds to steps-based recording interval
    } else {
        save_every = 0;
    }

    // getting note if present 
    if (argc == 8) string note = argv[7];
    
    // init traj vector to store time t and rxr state vars at time t
    vector<Row> traj;

    try {
        // running simulation from user spec config
        auto start = chrono::steady_clock::now();
        SimResult resultFinal = simulate_fixed(solver, y0, p, sc, dt, save_every, &traj);
        auto end = chrono::steady_clock::now();
        double run_time = chrono::duration<double>(end - start).count();

        cout << "steps = " << resultFinal.n_steps
             << "\n  saved_rows = " << traj.size()
             << "\n  final n = " << resultFinal.final_state[n_idx] 
             << "\n  runtime = " << run_time << "s" << endl;
    } catch (const exception & e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }
}