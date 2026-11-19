import argparse
import pandas as pd

log_path = "output/validation_log.csv"

def get_equil_csvs(solver):
    """
        Function will use the input solver name to get all csvs which will be used for an equilibrium check. All which are from that solver, and have no input reactivity

        Input:
            solver (string): the solver to run validation checks for

        Returns:
            equil_csvs (list): list will all of the csv names which will be used for specifically equilibirum checks
    """

    # reading log
    log = pd.read_csv(log_path) 

    ## getting rows from log where solver is one spec, and no reactivity input
    rows = log[(log["solver"] == solver) & (log["reactivity_input"] == 0)]

    # getting run IDs to find CSV paths
    run_ids = rows["run_id"].to_list()

    # getting CSV paths
    paths = [f"output/run_{id:03d}.csv" for id in run_ids]

    return paths, rows["sim_length"].to_list()



def check_equilibrium(paths, sim_lengths, tol = 1e-10):
    """
        Function takes in csv paths, simulation lengths, and a default tolerance, and reports if the run maintained the rxr steady state

        Input: 
            paths (list): list of csv paths to evaluate
            sim_lengths (list): list of simulation lengths in seconds
            tol (float64): tolerance level for reporting maintencance of steady state

    """
    print("  \n  EQUILIBRIUM CHECKS ~")
    for path, length in zip(paths, sim_lengths):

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
        print(f"    {length}{unit} {path} : {check} -- -- worst drift <{worst_drift:.2e}>\n")

def get_conv_csvs(solver):

    """
            Function will use the input solver name to get all csvs which will be used for an equilibrium check. All which are from that solver, and have no input reactivity
    
            Input:
                solver (string): the solver to run validation checks for
    
            Returns:
                equil_csvs (list): list will all of the csv names which will be used for specifically equilibirum checks
    """
    
    # reading log
    log = pd.read_csv(log_path) 
    
    ## getting rows from log where solver is the one specified, and the runs are for convergence checks 
    rows = log[(log["solver"] == solver) & (log["note"].str.contains("conv", na=False))]
    
    # getting run IDs to find CSV paths
    run_ids = rows["run_id"].to_list()
    
    # getting CSV paths
    paths = [f"output/run_{id:03d}.csv" for id in run_ids]

    return paths, rows["sim_length"].to_list()

def check_convergence():
    print("Unimplemented Method: 'check_convergence()'")

def main():
    # setting up to take cmd line args
    parser = argparse.ArgumentParser(description="validate one solver.")
    parser.add_argument("solver")
    args = parser.parse_args()

    # getting the solver user spec
    print(f"== Validation: {args.solver} ==")
    solver = args.solver

    # finding all equilibrium test csvs and their simulated runtimes
    paths, lengths = get_equil_csvs(solver)

    # seeimg if steady state checks pass
    check_equilibrium(paths, lengths)

    paths, lengths = get_conv_csvs(solver)

    print(paths, lengths)

# runnning main
if __name__ == "__main__":
    main()