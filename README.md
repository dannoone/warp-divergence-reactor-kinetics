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
* Byproducts/Precursors of fission go through a process called beta-decay which leads to the emission of neutrons
    * Occurs on a timescale of seconds to minutes after a fission reaction

* Without delayed neutrons, the rate of change of power would be very fast
    * Would make power change so quickly that a mechanical controller could not keep up to control reactivity.
* With $\beta \approx 0.65%$ for U-235, ROC of power is slowed enough to be controlled

### Thermal Feedback Model
* Starting with how much heat the reactor generates, denoted by $P = P_0 \cdot n_r$
    * where: $P_0$ and $n_r$ are full power heat and relative power respectively
        * *reminder* - relative power is 1 when reactor is at full power

* Then have to represent where this heat will land in the system (and how much of it)... <br>
&nbsp;&nbsp;&nbsp;&nbsp; *NOTE* - a distinction is made between coolant temperature entering the core ($T_e$), and leaving ($T_l$) <br>
&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; $T_c$ is the average coolant temperature: $T_c = (T_l + T_e) / 2$
    * Heat released into fuel:
        * $f_f \cdot P$

    * Heat released into coolant:
        * $(1 - f_f) \cdot P$

    * Heat moving from fuel to coolant:
        * $Q_{fc} = \Omega \cdot (T_f - T_c)$
      
    * Heat carried off by coolant flow
        * $Q_{out} = M \cdot (T_l - T_e)$

* Heat capacities here for the coolant and fuel measure how much energy (in MJ) it takes to warm the medium by 1 Kelvin
  * \*The values for $\mu_f \text{ and } \mu_c$ are listed in the parameter section below\*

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

1) **Fuel**
  $$
  \frac{dT_f}{dt} = \frac{f_f \cdot P - Q_{fc}}{\mu_f}
  $$

2) **Coolant**
  $$
  \frac{dT_l}{dt} = \frac{(1 - f_f) \cdot P + Q_{fc} - Q_{out}}{\mu_c}
  $$

### **Isotope Rate Equations**

## Parameters: Overview & Sources

<h3 align="center"><u>Kinetics</u></h3>
<div align="center">
  <table>
    <tr>
      <th>Symbol</th>
      <th>Meaning</th>
      <th>Value</th>
      <th>Unit</th>
      <th>Source</th>
    </tr>
    <tr>
      <td align="center">&beta;<sub>i</sub></td>
      <td>delayed fraction group i</td>
      <td>not included because there are multiple</td>
      <td>-</td>
      <td>[CR]</td>
    </tr>
    <tr>
      <td align="center">&lambda;<sub>i</sub></td>
      <td>precursor decay rate i</td>
      <td>not included because there are multiple</td>
      <td>1/s</td>
      <td>[CR]</td>
    </tr>
    <tr>
      <td align="center">&Lambda;</td>
      <td>prompt neutron generation time</td>
      <td>1.0e-4</td>
      <td>s</td>
      <td>[CR]</td>
    </tr>
  </table>
</div>

<h3 align="center"><u>Thermal Model</u></h3>
<div align="center">
  <table>
    <tr>
      <th>Symbol</th>
      <th>Meaning</th>
      <th>Value</th>
      <th>Unit</th>
      <th>Source</th>
    </tr>
    <tr>
      <td align="center">P<sub>0</sub></td>
      <td>nominal thermal power</td>
      <td>2500</td>
      <td>MW</td>
      <td>[CR]</td>
    </tr>
    <tr>
      <td align="center">f<sub>f</sub></td>
      <td>fraction of fission heat deposited into fuel</td>
      <td>0.98</td>
      <td>-</td>
      <td>[CR]</td>
    </tr>
    <tr>
      <td align="center">&mu;<sub>f</sub></td>
      <td>fuel heat capacity</td>
      <td>26.3</td>
      <td>MW*s/K</td>
      <td>[CR]</td>
    </tr>
    <tr>
      <td align="center">&mu;<sub>c</sub></td>
      <td>coolant heat capacity</td>
      <td>70.5</td>
      <td>MW*s/K</td>
      <td>[CR]</td>
    </tr>
    <tr>
      <td align="center">&Omega;</td>
      <td>fuel-to-coolant heat transfer</td>
      <td>6.53</td>
      <td>MW/K</td>
      <td>[CR]</td>
    </tr>
    <tr>
      <td align="center">M</td>
      <td>coolant flow x heat capacity</td>
      <td>92.8</td>
      <td>MW/K</td>
      <td>[CR]</td>
    </tr>
    <tr>
      <td align="center">T<sub>e</sub></td>
      <td>coolant inlet temperature</td>
      <td>563.15</td>
      <td>K</td>
      <td>[CR]</td>
    </tr>
    <tr>
      <td align="center">&alpha;<sub>f</sub></td>
      <td>fuel reactivity feedback</td>
      <td>-5.0e-5</td>
      <td>1/K</td>
      <td>[CR]</td>
    </tr>
    <tr>
      <td align="center">&alpha;<sub>c</sub></td>
      <td>coolant reactivity feedback</td>
      <td>+1.0e-5</td>
      <td>1/K</td>
      <td>[CR]</td>
    </tr>
  </table>
</div>

<h3 align="center"><u>Iodine & Xenon</u></h3>
<div align="center">
  <table>
    <tr>
      <th>Symbol</th>
      <th>Meaning</th>
      <th>Value</th>
      <th>Unit</th>
      <th>Source</th>
    </tr>
    <tr>
      <td align="center">&gamma;<sub>I</sub></td>
      <td>I-135 fission yield (incl. Te-135 parents)</td>
      <td>0.059</td>
      <td>-</td>
      <td>[DJ]</td>
    </tr>
    <tr>
      <td align="center">&gamma;<sub>X</sub></td>
      <td>Xe-135 fission yield</td>
      <td>0.059</td>
      <td>-</td>
      <td>[DJ]</td>
    </tr>
    <tr>
      <td align="center">&lambda;<sub>I</sub></td>
      <td>I-135 decay rate</td>
      <td>2.9e-5</td>
      <td>1/s</td>
      <td>[DJ]</td>
    </tr>
    <tr>
      <td align="center">&lambda;<sub>X</sub></td>
      <td>Xe-135 decay rate</td>
      <td>2.1e-5</td>
      <td>1/s</td>
      <td>[DJ]</td>
    </tr>
    <tr>
      <td align="center">&sigma;<sub>X</sub></td>
      <td>Xe-135 absorption cross-section</td>
      <td>3.0e-18</td>
      <td>cm<sup>2</sup></td>
      <td>[DJ]</td>
    </tr>
    <tr>
      <td align="center">&phi;<sub>0</sub></td>
      <td>full-power neutron flux</td>
      <td>3.0e13</td>
      <td>n/cm<sup>2</sup>/s</td>
      <td>unverified</td>
    </tr>
    <tr>
      <td align="center">&nu;</td>
      <td>neutrons per fission (U-235 thermal)</td>
      <td>2.4355</td>
      <td>-</td>
      <td>unverified</td>
    </tr>
  </table>
</div>



<h3 align="center"><u>Derived</u></h3>
<div align="center">
  <table>
    <tr>
      <th>Symbol</th>
      <th>Meaning</th>
      <th>Value</th>
      <th>Unit</th>
      <th>Source</th>
    </tr>
    <tr>
      <td align="center">&gamma;<sub>I</sub></td>
      <td>I-135 fission yield (incl. Te-135 parents)</td>
      <td>0.059</td>
      <td>-</td>
      <td>[DJ]</td>
    </tr>
    <tr>
      <td align="center">&gamma;<sub>X</sub></td>
      <td>Xe-135 fission yield</td>
      <td>0.059</td>
      <td>-</td>
      <td>[DJ]</td>
    </tr>
    <tr>
      <td align="center">&lambda;<sub>I</sub></td>
      <td>I-135 decay rate</td>
      <td>2.9e-5</td>
      <td>1/s</td>
      <td>[DJ]</td>
    </tr>
    <tr>
      <td align="center">&lambda;<sub>X</sub></td>
      <td>Xe-135 decay rate</td>
      <td>2.1e-5</td>
      <td>1/s</td>
      <td>[DJ]</td>
    </tr>
    <tr>
      <td align="center">&sigma;<sub>X</sub></td>
      <td>Xe-135 absorption cross-section</td>
      <td>3.0e-18</td>
      <td>cm<sup>2</sup></td>
      <td>[DJ]</td>
    </tr>
    <tr>
      <td align="center">&phi;<sub>0</sub></td>
      <td>full-power neutron flux</td>
      <td>3.0e13</td>
      <td>n/cm<sup>2</sup>/s</td>
      <td>unverified</td>
    </tr>
    <tr>
      <td align="center">&nu;</td>
      <td>neutrons per fission (U-235 thermal)</td>
      <td>2.4355</td>
      <td>-</td>
      <td>unverified</td>
    </tr>
  </table>
</div>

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

<a id="CR"></a>**[CR]** Chen, X., & Ray, A. (2020). On Singular Perturbation of Neutron Point Kinetics in the Dynamic Model of a PWR Nuclear Power Plant. *Sci*, 2(2), 36. https://doi.org/10.3390/sci2020036

<a id="DJ"></a>**[DJ]** Djaroum, B., Mohammedi, B., Khelil, A. K., & Laouar, S. (2023). Modeling of nuclear reactor core for power control simulation with temperature feedback and xenon concentration effect. *Algerian Journal of Engineering and Technology*, 8(2), 212–219. https://doi.org/10.57056/ajet.v8i2.125

<a id="MER"></a>**[MER]** Mercier, B., Ziliang, Z., Liyi, C., & Nuoya, S. (2020). Modeling and control of xenon oscillations in thermal neutron reactors. *EPJ Nuclear Sciences & Technologies*, 6, 48. https://www.epj-n.org/articles/epjn/full_html/2020/01/epjn190079/epjn190079.html

<a id="DOE"></a>**[DOE]** U.S. Department of Energy (1993). *DOE Fundamentals Handbook: Nuclear Physics and Reactor Theory*, DOE-HDBK-1019/2-93, Module 3: Reactor Theory (Nuclear Parameters).