# Warp Divergence in GPU-Accelerated Reactor Point Kinetics

This projet studies how GPU efficiency drops when simulations on threads in the same warp need different amounts of work -
in this case different amounts of solver steps. The workload is a point-kinetics nuclear reactor model (11 coupled ODEs)
run under different reactivity stepped scenarios. The warp divergence in this workload will be characterized and a potential 
binning solution will be explored. -> this project will be expanded upon and this is mainly the simulation setup.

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