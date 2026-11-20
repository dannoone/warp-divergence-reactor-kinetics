#!/bin/bash
# usage: bash scripts/run_validation.sh solver

S=$1
B="build/validate_solvers"

$B $S 0 10 300 0.001 0.1 "equilibrium 300s"
$B $S 0 10 172800 0.001 60 "equilibrium 48h"
$B $S 0.1 10 300 0.001 0.1 "step +0.1$"
$B $S -0.1 10 300 0.001 0.1 "step -0.1$"
$B $S 0.1 10 15 0.0005 0.005 "jump zoom"
$B $S 0.1 10 300 0.1 0.1 "blowup dt 0.1"

for DT in 0.01 0.002 0.001 0.0005; do
    $B $S 0.1 10 300 $DT 0.1 "conv dt $DT"
    $B $S 0.1 10 172800 $DT 60 "conv dt $DT"
done