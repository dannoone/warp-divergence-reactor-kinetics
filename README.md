# Characterizing and Mitigating Warp Divergence in GPU-Accelerated Reactor Point Kinetics
This project studies how GPU efficiency drops when threads in the same warp need different amounts of solver work. The workload is an 11-variable stiff reactor point-kinetics model (power, six delayed-neutron precursors, fuel/coolant temperature, iodine-135 & xenon-135 concentrations) run under different reactivity-step scenarios.

<div align = "center"><strong>Research Questions</strong></div>

<p align="center"> [1] How does warp efficiency degeade as the severity of reactivity step varies across a warp? <br> [2] Does binning simulations by severity recover the lost throughput?</p>

## Status

<div align="center">
  <table>
    <tr>
      <th>Component</th>
      <th>Status</th>
      <th>Notes</th>
    </tr>
    <tr>
      <td>Reactor model + parameters</td>
      <td>Done</td>
      <td>Sources found <a href="docs/PARAMETERS.md">here</a></td>
    </tr>
    <tr>
      <td>Fixed-step Euler solver</td>
      <td>Done</td>
      <td>Validated (see below validation section)</a></td>
    </tr>
    <tr>
      <td>Validation pipeline</td>
      <td>Done</td>
      <td>Reproducible with one script (scripts/run_validation.sh)</td>
    </tr>
    <tr>
      <td>Adaptive implicit solver</td>
      <td>Not Started</td>
      <td>Needed because model is stiff</td>
    </tr>
    <tr>
      <td>Ensemble builder</td>
      <td>Not Started</td>
      <td>Varies reactivity step size (severity) across runs</td>
    </tr>
    <tr>
      <td>OpenMP / CUDA backends</td>
      <td>Not Started</td>
      <td></td>
    </tr>
  </table>
</div>

## Quick Start

Requires g++ with C++17 and Python 3 with pandas, numpy, and matplotlib.

To make sure that the model and solvers function on your machine...
```
g++ -std=c++17 -Wall -Wextra -Wshadow -O2 src/test_reactor.cxx -o build/test_reactor
g++ -std=c++17 -Wall -Wextra -Wshadow -O2 src/test_solvers.cxx -o build/test_solvers
build/test_reactor && build/test_solvers
```

*NOTE* -> while this is messy right now, things will most likely be combined into bash scripts later to make these steps more streamlined.

To reproduce the validation... <br>
- need to choose a solver to validate with and bash script will run 14 different validation runs
- for python scrips, need to also include the path to the log created by the bash script
- *NOTE* -> all results here will land in `output/*`

```
bash scripts/run_validation.sh <solver>
python scripts/validate.py <solver> <log_path>
python scripts/run_plots.py <solver> <log_path>
``` 
## Validation Results

<div align="center">
  <table>
    <tr>
      <th>Check</th>
      <th>What it tests</th>
      <th>Result</th>
    </tr>
    <tr>
    <td>Equilibrium</td>
      <td>State stays at steady state when no external reactivity is input</td>
      <td>PASS</td>
    </tr>
    <tr>
    <td>Convergence 300 s</td>
      <td>Error shrinks as dt shrinks (Euler: constant slope)</td>
      <td>PASS</td>
    </tr>
    <tr>
    <td>Convergence 48 h</td>
      <td> Same, over the xenon timescale</td>
      <td>PASS</td>
    </tr>
    <tr>
    <td>Stiffness</td>
      <td>Explicit Euler stable at dt = 0.01 s, NaN at 0.1 s</td>
      <td></td>
    </tr>
  </table>
</div>

<br>

![48 h response](imgs/euler_48h.png)


Plot Depicts: relative change in power, iodine, and xenon after a reactivity step. <br>
&nbsp;&nbsp;&nbsp;&nbsp;* Xenon dip, iodine peak, and damped oscillation take hours, while power response takes seconds. <br>
&nbsp;&nbsp;&nbsp;&nbsp;* **This gap in response is why the problem is stiff**

## Model Overview

State vector (11 variables, relative to full-power steady state where noted)

| Index | Symbol | Meaning |
|---|---|---|
| 0 | n_r | relative power |
| 1–6 | $c_1–c_6$ | relative precursor concentrations |
| 7 | $T_f$ | fuel temperature (K) |
| 8 | $T_l$ | coolant outlet temperature (K) |
| 9 | $I_r$ | relative I-135 |
| 10 | $X_r$ | relative Xe-135 |

Governing equations (more detail in the docs)

- Kinetics: 
    * $\frac{dn_r}{dt} = \big[ \frac{\rho - \beta}{\Lambda} \big] \cdot n + \sum_{i = 1} \frac{\beta_i}{\Lambda} \cdot c_i$ 
    * $\frac{dc_i}{dt} = \lambda_i \cdot (n - c_i)$
- Thermal:
    * $\frac{dT_f}{dt} = \frac{f_f * P - Q_{fc}}{\mu_f}$
    * $\frac{dT_l}{dt} = \frac{(1-f_f) * P + Q_{fc}-Q_{out}}{\mu_c}$
- Isotopes:
    * $\frac {dI_r}{dt} = \lambda_I (n_r - I_r)$
    * $\frac{dX_r}{dt} = (\lambda_X + b) (f_x n_r + f_II_r) - (\lambda_X + b \text{ } n_r)X_r$
- Reactivity:
    * $\rho = \rho_{ext} + \alpha_f \cdot \Delta T_f + \alpha_c \cdot \Delta T_c - k_X(X_r - 1),$ where $\rho_{ext} = D \cdot \beta$ after step time 

**Why it's stiff:** 
* Power responds in seconds, and xenon in hours. An explicit solver's step is limited by the fast mode, while the simulation must run over the slow one

Background on fission, delayed neutrons, and other imperative nuclear physics/dynamics: [docs/BACKGROUND.md](docs/BACKGROUND.md).

## Parameters
Kinetics and thermal constants are from [[CR]](#CR), xenon and iodine constants from [[DJ]](#DJ), flux ($\phi_0$) from [[MER]](#MER), and $\nu$ from [[DOE]](#DOE). <br>
&nbsp;&nbsp;&nbsp;&nbsp;Derived constants are computed in `make_params()` within reactor.hxx. <br>
&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;Full tables: [docs/PARAMETERS.md](docs/PARAMETERS.md).
## Project Layout
```
src/
  reactor.hxx           parameters, state, rates
  solvers.hxx           Euler step, solver lookup
  simulate.hxx          fixed-step loop, trajectory saving
  misc_utils.hxx        run IDs and log writing
  validate_solvers.cxx  command-line runner
  test_reactor.cxx      unit tests for the model
  test_solvers.cxx      unit tests for the solver
scripts/
  run_validation.sh     reproduces all validation runs
  validate.py           equilibrium and convergence checks
  run_plots.py          plots validation results to validate model
output/                 logs, CSVs, plots (not committed)
```
## Design Decisions

- Every run is logged with its parameters and compile flags so that results can be reproduced.
- Fixed-step implemented prior to adaptive, so integrator is validated prior to harder solvers.
- Validation scripts take solver name as argument, so they work for every solver.
- State is relative (steady state = 1), so one set of equations covers any power level.

## Next Steps

**NEXT**: adaptive implicit solver, ensemble builder, OpenMP, CUDA, then divergence measurements and binning study.

## AI Usage & References

for AI Usage, See: [AI_USAGE.md](AI_USAGE.md)

<a id="CR"></a>**[CR]** Chen, X., & Ray, A. (2020). On Singular Perturbation of Neutron Point Kinetics in the Dynamic Model of a PWR Nuclear Power Plant. *Sci*, 2(2), 36. https://doi.org/10.3390/sci2020036

<a id="DJ"></a>**[DJ]** Djaroum, B., Mohammedi, B., Khelil, A. K., & Laouar, S. (2023). Modeling of nuclear reactor core for power control simulation with temperature feedback and xenon concentration effect. *Algerian Journal of Engineering and Technology*, 8(2), 212–219. https://doi.org/10.57056/ajet.v8i2.125

<a id="MER"></a>**[MER]** Mercier, B., Ziliang, Z., Liyi, C., & Nuoya, S. (2020). Modeling and control of xenon oscillations in thermal neutron reactors. *EPJ Nuclear Sciences & Technologies*, 6, 48. https://www.epj-n.org/articles/epjn/full_html/2020/01/epjn190079/epjn190079.html

<a id="DOE"></a>**[DOE]** U.S. Department of Energy (1993). *DOE Fundamentals Handbook: Nuclear Physics and Reactor Theory*, DOE-HDBK-1019/2-93, Module 3: Reactor Theory (Nuclear Parameters).