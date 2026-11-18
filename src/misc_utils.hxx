#pragma once
#include <algorithm>
#include <stdexcept>
#include <cctype>
#include <string>
#include <filesystem>
#include <iostream>
#include <sstream>
#include <fstream>
#include <iomanip>

inline std::string toLowerCase(std::string raw) {
    std::transform(raw.begin(), raw.end(), raw.begin(),
                [](unsigned char c) {return tolower(c); });
    return raw;
}

inline long get_run_id(std::string log_path) {
    long lines = 0; // getting run id
    {
        std::ifstream in(log_path);
        std::string line;
        while (std::getline(in, line)) lines++;
    }
    long run_id = std::max(1L, lines);
    return run_id;
}

inline std::string get_output_filename(long run_id) {
    std::ostringstream name; // string builder
    name << "output/run_" << std::setw(3) << std::setfill('0') << run_id << ".csv"; // padding for 3 digits, filling w/ 0s and putting last as run_id
    std::string output_file = name.str();

    return output_file;
}

inline void append_log_row(const std::string & log_path, long run_id, const std::string & backend, 
    const std::string solver, double D, double t_s, double t_end, double dt, long record_interval_steps, 
    double record_interval_secs, long n_steps, double final_n, double runtime_s, std::string note) {

    // checking if log exists before opening
    bool exists = std::filesystem::exists(log_path);

    std::ofstream log(log_path, std::ios::app); // append mode
    if (!log) throw std::runtime_error("could not open log: " + log_path);


    // commas inside note would break csv...need to replace
    std::replace(note.begin(), note.end(), ',', ';');

    // if the log is not created yet, need to write header for it (append mode 'log' will create file if doesnt exsist)
    if (!exists) {
        log << "run_id,backend,solver,reactivity_input,time_input,sim_length,time_step,record_interval_steps,record_interval_secs,record_interval_mins,record_interval_hrs,n_steps,final_n,runtime_s,note\n";
    }

    // calculating the mins and hrs for record_interval in secs
    double record_interval_mins = (double) record_interval_secs / 60 ;
    double record_interval_hrs = record_interval_mins / 60;

    log << std::setprecision(12) 
        << run_id << "," << backend << "," << solver << "," << D << "," << t_s << "," << t_end << "," << dt << "," 
        << record_interval_steps << "," << record_interval_secs << "," << record_interval_mins << "," << record_interval_hrs << "," << n_steps << "," << final_n << "," << runtime_s << "," << note << "\n";
}