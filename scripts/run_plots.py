import pandas as pd
import matplotlib.pyplot as plt
import argparse

def val_plot_48h(solver, log_path):

    try: 
         log = pd.read_csv(log_path)
    except FileNotFoundError:
        raise SystemExit(f"The specified log path '{log_path}' was not found.")
         
    
    ## getting rows from log where solver is the one specified, and with the proper run config for 48 plot validation of relative n, I, and Xe
    rows = log[(log["solver"] == solver) & (log["sim_length"] == 172800) & (log["reactivity_input"] == 0.1) & (log["time_step"] == 0.001)]

    # making sure rows are not empty
    if len(rows) == 0:
        raise SystemExit(f"There were no 48h validation runs found for the specified solver '{solver}'")

    data = pd.read_csv(f"output/run_{rows["run_id"].to_list()[0]:03d}.csv")

    states = data.drop(columns = "t")
    rel_states = states / states.iloc[0] - 1 # setting state values relative to their starting values

    # getting time in hours
    hours = data["t"] / 3600

    fig, axes = plt.subplots(3, 1, sharex=True, figsize = (8,9))

    labels = {"n": r"$\Delta n / n_0$", "I": r"$\Delta \mathcal{I} / I_0$", "X": r"$\Delta Xe / Xe_0$"}

    cols = ["n", "I", "X"]

    fig.suptitle(r"Relative Change Over 48h Simulation, $\rho_{ext} = 0.1\$$")
    fig.tight_layout()

    for ax, col in zip(axes, cols):
        ax.plot(hours, rel_states[col])
        ax.set_ylabel(labels[col])
        ax.set_xlim(right=48)
        ax.set_xticks([6, 12, 18, 24, 30, 36, 42, 48])
        ax.grid(True, alpha = 0.3)

    axes[-1].set_xlabel("time (hours)")
    fig.savefig("output/plots/euler_48h.png", bbox_inches = "tight", dpi = 150)

def main():

    parser = argparse.ArgumentParser(description="validation plots for one solver")
    parser.add_argument("solver")
    parser.add_argument("log_path")
    args = parser.parse_args()

    solver = args.solver
    log_path = args.log_path


    val_plot_48h(solver, log_path)

if __name__ == "__main__":
    main()