#include <iostream>
#include <cmath>
#include "reactor.hpp"

// instantiating a rxr model at steady state for testing
Params p = make_params();
State y = steady_state(p);
Scenario sc = {0.0, 1.0, 100.0};


