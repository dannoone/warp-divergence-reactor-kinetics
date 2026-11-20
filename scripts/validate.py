import argparse
import pandas as pd
import numpy as np

def get_equil_csvs(solver, log_path):
    """
    Function will use the input solver name to get all csvs which will be used for an equilibrium check. All which are from that solver, and have no input reactivity

    Parameters:
    solver (string): the solver to run validation checks for
    log_path (string): path to the log to search in

    Returns:
    equil_csvs (list): list will all of the csv names which will be used for specifically equilibirum checks
    """

    # reading log, printing message if not readable
    try: 
        log = pd.read_csv(log_path)
    except FileNotFoundError:
        raise SystemExit(f"The specified log path '{log_path}' was not found.")
     

    ## getting rows from log where solver is one spec, and no reactivity input
    rows = log[(log["solver"] == solver) & (log["reactivity_input"] == 0)]

    if len(rows) == 0:
        raise SystemExit(f"There were no equilibrium check runs found for the specified solver '{solver}'")

    # getting run IDs to find CSV paths
    run_ids = rows["run_id"].to_list()

    # getting CSV paths
    paths = [f"output/run_{id:03d}.csv" for id in run_ids]

    return paths, rows["sim_length"].to_list()



def check_equilibrium(solver, log_path, tol = 1e-10):
    """
        Function takes in csv paths, simulation lengths, and a default tolerance, and reports if the run maintained the rxr steady state

        Input: 
            paths (list): list of csv paths to evaluate
            sim_lengths (list): list of simulation lengths in seconds
            tol (float64): tolerance level for reporting maintencance of steady state

    """

    # getting steady-state check runs from log

    paths, lengths = get_equil_csvs(solver, log_path)
    print("  \n  EQUILIBRIUM CHECKS ~")
    for path, length in zip(paths, lengths):

        # reading a given path to a df
        data = pd.read_csv(path)

        # getting just the state cols
        states = data.drop(columns = "t")

        # calculating how far each pt in each col is from its starting value, getting the max for each
        drift = (states - states.iloc[0]).abs().max()

        # getting the largest distance of all state vars from steady state
        worst_drift = drift.max()

        # seeing if SS was maintained
        if worst_drift <= tol:
            check = "PASS" # yes
        else:
            check = "*FAIL*" # no

        # setting time format to report
        if length/60 <= 1:
            length = length
            unit = "s"
        elif (length/60 > 1) & (length/60/60 <= 1):
            length = length/60
            unit = "m"
        else:
            length = length/60/60
            unit = "h"

        # reporting test result
        print(f"    {length}{unit} {path} : {check} -- -- worst drift <{worst_drift:.2e}>")

def get_conv_csvs(solver, log_path, sim_length):
    """
    Function will use the input solver name to get all csvs which will be used for a convergence check. All which are from that solver, 
    have 'conv' in their note column in the log, and were run for the simulation length specified

    Parameters:
    solver (string): the solver to run validation checks for
    log_path (string): path to the log to search in

    Returns:
    list: list with all of the csv names which will be used for specifically equilibirum checks
    """
    
    # reading log, printing message if not readable
    try: 
        log = pd.read_csv(log_path)
    except FileNotFoundError:
        raise SystemExit(f"The specified log path '{log_path}' was not found.") 
    
    ## getting rows from log where solver is the one specified, and the runs are for convergence checks 
    rows = log[(log["solver"] == solver) & (log["note"].str.contains("conv", na=False)) & (log["sim_length"] == sim_length)]

    # making sure there are runs found in the log for the solver spec and for conv check
    if len(rows) == 0:
            raise SystemExit(f"There were no convergence check runs found for the specified solver '{solver}'")
    
    # getting run IDs to find CSV paths
    run_ids = rows["run_id"].to_list()
    
    # getting CSV paths
    paths = [f"output/run_{id:03d}.csv" for id in run_ids]

    return paths, rows["sim_length"].to_list(), rows["time_step"].to_list()

# SOME NOTES ON CONVERGENCE CHECKS
# euler -> 1st order method, for step size dt, off from true answer by amt propto h
        # n_h(t) approx = n_true(t) + C * h (C => some constant depends on prob)
            # do NOT know n_true, bc no formula for full rxr model, cannot measure error directly

        # MUST USE A TRICK: subtract two runs w/ different step sizes -> unknown true answer cancels (done below for two runs a and b w/ dif dts)
            # n_a - n_b ~= (n_true + C*dt_a) - (n_true + C*dt_b) = C * (dt_a - dt_b)
                # dividing both sided by (dt_a - dt_b) => C -> this is the "SLOPE"

            # 1st order methods (EULER) -> neigboring pairs should give same slope C -> NO? something wrong w/ solver
            # higher order (RK4) -> slopes fall as dt shrinks

def check_convergence(solver, log_path, sim_length, ratio_tol = 1.5):
    """
    Function takes all run data which is specified as a convergence check for a specific solve and simulation time in log, and checks to ensure that 
    the max absolute value of realtive power (max|dn|) decreases as time step dt does, and that the slope C remains constant across time steps within some tolerance.

    Parameters:
    solver (string): the solver to check convergence for.
    log_path (string): path where the log is located in the directory.
    sim_length(int): simulation length to run convergence checks for (in seconds)
    ratio_tol(float): tolerance ratio, as long as difference between smallest dt pair slopes is below, PASS, otherwise FAIL

    """
    # getting csv paths and sim lengths
    paths, lengths, dts = get_conv_csvs(solver, log_path, sim_length)

    temp_df = pd.DataFrame({
        "dts": dts,
        "paths": paths,
        "lengths": lengths
    })

    temp_df = temp_df.sort_values("dts", ascending=False)
    temp_df = temp_df.reset_index(drop=True)

    paths = temp_df["paths"].to_list()
    lengths = temp_df["lengths"].to_list()
    dts = temp_df["dts"].to_list()

    # making sure there are enough runs 
    if len(paths) < 3:
        raise SystemExit("need at least 3 runs with different dt for a convergence check, *make sure the notes col is labeled with 'conv'*")

    # getting a list of data from all runs in convergence check
    data = [pd.read_csv(path) for path in paths]

    # checking for same save times -> would cause issues in checks below if not
    for df in data[1:]:
        if len(df) != len(data[0]) or not np.allclose(df["t"], data[0]["t"]):
            raise SystemExit("convergence runs don't share the same save times")

    # getting relative power level cols for each conv run
    ns = [df["n"].to_numpy() for df in data]

    # init for Cs list
    Cs = []

    length = sim_length

    if length/60 <= 1:
        length = length
        unit = "s"
    elif (length/60 > 1) & (length/60/60 <= 1):
        length = length/60
        unit = "m"
    else:
        length = length/60/60
        unit = "h"

    # finding those slope values (Cs) as discussed above signature
    print(f"  \n  CONVERGENCE CHECKS [{length}{unit}] ~")
    print(f"    {'dt_a':>8}    {'dt_b':>8}     {'max |dn|':>10}    {'slope':>10}")
    for i in range(len(paths) - 1):
        diff = np.abs(ns[i] - ns[i + 1]).max() # take the n col from a and find abs diff from n col of b, get the max abs diff
        slope = diff / abs(dts[i] - dts[i + 1]) # take this max abs diff between n cols of runs a and b to get C by dividing by abs dif of time steps (dts)
        Cs.append(slope) # append it to the list
        print(f"    {dts[i]:>8}    {dts[i+1]:>8}    {diff:>10.2e}    {slope:>10.3e}")

    # judging convergence: two smallest dt pairs should have about same slope
    a, b = Cs[-2], Cs[-1]
    ratio = max(a,b) / min(a,b)
    status = "PASS" if ratio <= ratio_tol else "*FAIL*"
    print(f"    \n      {status} -- -- -- last pair {'only' if status == "PASS" else ""} differs by x{ratio:.2f}\n")




def main():

    # setting up to take cmd line args
    parser = argparse.ArgumentParser(description="validate one solver.")
    parser.add_argument("solver")
    parser.add_argument("log_path")
    args = parser.parse_args()

    # getting the solver user spec
    print(f"== Validation: {args.solver} ==")
    solver = args.solver
    log_path = args.log_path # now taking log_path as a cmd line arg

    # seeing if steady-state checks pass, should be no change across length of sim
    check_equilibrium(solver, log_path)

    # checking if solver converges
    check_convergence(solver, log_path, 300) # first for short term, looking at fast moving state vars
    check_convergence(solver, log_path, 172800) # then to see how long term is w/ I/Xe (coupled w/ n so effects would show)

    

# runnning main
if __name__ == "__main__":
    main()