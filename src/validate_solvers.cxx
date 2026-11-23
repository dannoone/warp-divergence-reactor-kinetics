#include <vector>
#include <cmath>
#include <chrono>
#include <fstream>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <exception>
#include "reactor.hxx"
#include "solvers.hxx"
#include "simulate.hxx"
using namespace std;

//**simulate_fixed(const std::string & solver, const State y0, const Params & p, const Scenario & sc, 
                                // double dt, long save_every = 0, std::vector<Row> * tradjectory = nullptr)

// run with cmd: file solver_name D t_s t_end dt  save_every*optional [note]*optional
              // 0    1           2 3   4     5   6                   7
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
    long save_every = 0;
    double record_interval_placeholder = 0.0;

    if (argc >= 7) {
        double record_interval = stod(argv[6]);
        record_interval_placeholder = record_interval;

        if (record_interval < 0) {
            cerr << "Error: record interval: " << record_interval << " [must be positive]" << endl;
            return 1;
        }

        save_every = max(1ll, llround(record_interval / dt)); // converting from user input seconds to steps-based recording interval
    }

    // getting note if present 
    string note = (argc >= 8) ? argv[7] : "";
    
    // init traj vector to store time t and rxr state vars at time t
    vector<Row> traj;

    try {
        // running simulation from user spec config
        auto start = chrono::steady_clock::now();
        SimResult resultFinal = simulate_fixed(solver, y0, p, sc, dt, save_every, &traj);
        auto end = chrono::steady_clock::now();
        double run_time = chrono::duration<double>(end - start).count();

        cout << "Running..." << "\n  solver = " << solver << ", rho = " << sc.D << ", step size = " << dt << "\n  Saving every: " << save_every << " steps, Simulated Time: " << sc.t_end << " seconds " << endl;
        cout << "    ~SUMMARY~    \n  steps = " << resultFinal.n_steps
             << "\n    saved_rows = " << traj.size()
             << "\n    final n = " << resultFinal.final_state[n_idx] 
             << "\n    runtime = " << run_time << "s" << endl;

        // log path
        filesystem::create_directories("output"); // create output dir if does not exist
        string log_path = "output/validation_log.csv";
        long run_id = get_run_id(log_path); // getting this specific run's id

        // saving traj results to a csv
        if (save_every > 0) {
            string filename = get_output_filename(run_id); // output sim data filename
            ofstream out(filename); // output stream init

            if (!out) {
                cerr << "Error: could not open " << filename << endl; // error if could NOT open
                return 1;
            }

            out << setprecision(12); 
            out << "t,n,c1,c2,c3,c4,c5,c6,Tf,Tl,I,X\n"; // csv header row
            
            for (const Row& row : traj) {
                out << row.t;
                for (int i = 0; i < 11; i++) { // writing data for each Row in traj vector
                    out << "," << row.y[i];
                }
                out << "\n";
            }

            cout << "wrote " << traj.size() << " rows to " << filename << "\n" << endl; // confirmation message
        }

        append_log_row(log_path, run_id, "sequential", solver, sc.D, sc.t_s, sc.t_end, dt, save_every, record_interval_placeholder, resultFinal.n_steps, resultFinal.final_state[n_idx], run_time, note);

    } catch (const exception & e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }
}