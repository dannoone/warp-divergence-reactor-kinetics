#include <iostream>
#include <fstream>
#include <cmath>
#include <string>
#include <iomanip>
#include <sstream>
#include <chrono>
#include <filesystem>
#include "reactor.hxx"
#include "solvers.hxx"
#include "misc_utils.hpp"
using namespace std;


// build/run_fixed solver D t_s t_end dt record_interval [note for run log]*optional
// 0               1      2 3   4     5  6               7

int main(int argc, char * argv[]) {

    if (argc < 7) { // check to ensure proper args passed, changed now bc doing log, and automatic output file name, note for log is optional
        cout << "usage: run solver D t_s t_end dt record_interval [note_for_log]" << endl;
        return 1;
    }

    Params p = make_params();
    State y = steady_state(p);
    
    string solver_raw = argv[1]; // getting solver to use
    double D = stod(argv[2]);
    double t_s = stod(argv[3]);
    double t_end = stod(argv[4]);
    double dt = stod(argv[5]);
    double record_interval = stod(argv[6]);

    string note = (argc > 7) ? argv[7] : ""; // getting note if present in argv[7]

    string solver = toLowerCase(solver_raw);

    // making sure dt, t_end, and interval are pos
    if (dt <= 0 || t_end <= 0 || record_interval <= 0) {
        cerr << "error: dt, t_end and record_interval must be positive" << endl;
        return 1;
    }


    Scenario sc = {D, t_s, t_end};

    // choosing correct solver to use, spec by user
    using StepFn = State (*)(double, const State&, double, const Params&, const Scenario&);

    StepFn step = nullptr;
    if (solver == "euler") step = euler_step;
    else if (solver == "rk4") { cerr << "rk4 not implemented yet" << endl; return 1; } // still need to implement**
    else {cerr << "unknown solver: " << solver << endl; return 1;} // give error message and return if input solver not expected 


    // Making sure output directory is present
    filesystem::create_directories("output"); // will do nothing if already exists
    // Getting RUN_ID by counting how many rows in run_log.csv so far...
    const string log_path = "output/run_log.csv";
    long lines = 0;
    {
        ifstream in(log_path);
        string line;
        while (getline(in, line)) lines++;
    }
    long run_id = max(1L, lines);

    // creating the output file name for the run
    ostringstream name; // string builder
    name << "output/run_" << setw(3) << setfill('0') << run_id << ".csv"; // padding for 3 digits, filling w/ 0s and putting last as run_id
    string output_file = name.str();

    // converting seconds into num steps, for writing to csv
    long save_every = max(1ll, llround(record_interval / dt));
    long n_steps = llround(t_end / dt);
    double t = 0.0;

    // making sure file can be written to
    ofstream out(output_file);
    if (!out) {
        cerr << "error: could not open " << output_file << endl;
        return 1;
    }
    out << "t,n_r,c1,c2,c3,c4,c5,c6,Tf,Tl,I,X\n"; // writing header to file
    out << setprecision(12);

    auto start = chrono::steady_clock::now(); // tracking runtime of solver
    for (long k = 0; k <= n_steps; k++) {

        if (k % save_every == 0) {
            out << t;
            for (int i = 0; i < 11; i++) {
                out << "," << y[i];
            }
            out << "\n";
        }

        y = step(t, y, dt, p, sc);
        t += dt;
    }
    double runtime = chrono::duration<double>(chrono::steady_clock::now() - start).count();

}