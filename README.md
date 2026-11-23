# Warp Divergence in GPU-Accelerated Reactor Point Kinetics

This project studies how GPU efficiency drops when simulations on threads in the same warp need different amounts of work -
in this case different amounts of solver steps. The workload is a point-kinetics nuclear reactor model (11 coupled ODEs)
run under different reactivity stepped scenarios. The warp divergence in this workload will be characterized and a potential 
binning solution will be explored. -> this project will be expanded upon and this is mainly the simulation setup.


## Lumped Reactor Model Described
* The total build of this physics model is a combination of the classical point kinetics equations, a thermal feedback model, and isotope poisoning.
*\*all parameters were obtained from past work as detailed in the REFERENCES section\**

### Fission & Chain Reaction Basics
The entire reactor dynamics model is based on the principles of nuclear fission and the chain reaction. The general process is as follows...

1) A neutron hits an atom's nucleus (Uranium-235 in this case)
2) The atom's nucleus splits, forming a new element, and the split releases...
    * Energy, mostly as heat, and
    * approximately 2.4 new neutrons, which cause more splits $\Rightarrow$ CHAIN REACTION

A multiplication factor *k* describes the average number of neutrons from generation $t$, which cause a split in generation $t + 1$. Which also describes CRITICALITY.
> $k = 1 \Rightarrow $ CRITICAL         ; power is steady <br>
> $k > 1 \Rightarrow $ SUPERcritical    ; power will grow <br>
> $k < 1 \Rightarrow $ SUBcritical      ; power will die

The value used in the model however is *reactivity*, denoted by $\rho$ <br>
* Measures how far from critical a reactor is <br>
    *  $\rho = (k - 1) / k$, in this model measured in **DOLLARS**

To calculate dollars of reactivity $\rightarrow \frac{\rho}{\beta}$ <br>
&nbsp;&nbsp;&nbsp;&nbsp;where $\beta \Rightarrow$ delayed-neutron fraction, or fraction of fission neutrons which arrive late rather than instantaneously. <br>
&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; $\beta \approx 0.0065$ for U-235

### Delayed Neutron Groups
* By Products/Precursors of fission go through a process called beta-decay which leads to the emission of neutrons
    * Occurs on a timescale of seconds to minutes after a fission reaction

* Without delayed neutrons, the rate of change of power would be very fast
    * Would make power change so quickly that a mechanical controller could not keep up to control reactivity.
* With $\beta \approx 0.65%$ for U-235, ROC of power is slowed enough to be controlled

### Thermal Feedback Model
* Further info about heat component of model

### Isotope Poisoning
* Further info about I/Xe heat component of model






## Rate Equations & Model Structure
### **Point Kinetics Rate Equations**
1) **Relative Neutron Density** (Normalized Form)
    * A measure of how many neutrons are around (n), is proportional to the number of splits per second, is proportional to the energy/heat output
        * The model tracks relative neutron density, $n_r$ and calls it power
            * When $n_r = 1$, the reactor is at full power

    $$
    \frac{dn}{dt} = \big[ \frac{\rho - \beta}{\Lambda} \big] \cdot n + \sum_{i=1} \frac{\beta_i}{\Lambda} \cdot c_i
    $$

2) **Delayed Neutron Precursor Groups** [$c_1, ..., c_6$] 
    * Six groups, as specified in prior work and fundamental dynamics texts
    $$
    \frac{dc_i}{dt} = \lambda_i \cdot (n - c_i)
    $$

### **Thermal Feedback Rate Equations **

1) **Fuel **

### **Isotope Rate Equations**

## PARAMETERS: Sources & Explanations

## Directory Strucure & Plan
## Structure (so far)
> in src/
* *reactor.hxx* -> contains everything to set the reactor up and calculate the rates so far
* *solvers.hxx* -> implementation file for all of the solvers, right now only Euler Integration
* *test_reactor.cxx* -> Runs some simple tests to make sure basic function of rxr sim is correct
* *test_solvers.cxx* -> Runs some simple tests to make sure solver(s) work properly

## How to build currently -> so far just testing function of rxr state sim
Requires g++ with C++17 support. From the project directory:

*To Test The Reactor*
```
g++ src/test_reactor.cxx -o build/test_reactor
```

*To Test The Solver(s)*
```
g++ src/test_solvers.cxx -o build/test_solvers
```
## How to run tests on reactor and solvers (currently just Euler)

```
build/test_reactor
```

```
build/test_solvers
```

# REFERENCES