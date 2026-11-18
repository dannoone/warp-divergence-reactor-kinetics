import argparse
import pandas as pd
import numpy as np

log_path = "output/validation_log.csv"

def get_equil_csvs(solver):
    """
        Function will use the input solver name to get all csvs which will be used for an equilibrium check

        Input:
            solver (string): the solver to run validation checks for

        Returns:
            equil_csvs (np array): array will all of the csv names which will be used for specifically equilibirum checks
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



print(get_equil_csvs("euler"))