#include <iostream>
#include <fstream>
#include <cmath>
#include <string>
#include "reactor.hxx"
#include "solvers.hxx"
#include "misc_utils.hpp"
#include <iomanip>
using namespace std;

// build/run_fixed solver D t_s t_end dt record_interval [note for run log]*optional
// 0         1      2 3   4     5  6               7

int main(int argc, char * argv[]) {

    if (argc < 7) { // check to ensure proper args passed, changed now bc doing log, and automatic output file name, note for log is optional
        cout << "usage: run D t_s t_end dt record_interval output_file.csv" << endl;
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

    string note = (argc > 7) ? argv[7] : ""; // getting note if present in argv[6]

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
    else if (solver == "rk4") step = nullptr; // still need to implement**
    else {cerr << "unknown solver: " << solver << endl; return 1;} // give error message and return if input solver not expected 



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

}