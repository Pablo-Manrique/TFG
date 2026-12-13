#include <VavoulisCGCModelQ10.h>
#include <DifferentialNeuronWrapper.h>
#include <RungeKutta4.h>
#include <SystemWrapper.h>
#include <iostream>
#include "args_parse.hpp"

typedef RungeKutta4 Integrator;
typedef DifferentialNeuronWrapper<SystemWrapper<VavoulisCGCModelQ10<double>>, Integrator> Neuron;

int main(int argc, char **argv) {
  auto params = parse_args(argc, argv);

  auto args = build_model_args<Neuron>(params);
  double i_ext = params.at("i_ext");

  Neuron n(args);

  // De momento, las variables no las ponemos
  n.set(Neuron::v, 0);
  n.set(Neuron::h, 1);
  n.set(Neuron::r, 1);
  n.set(Neuron::a, 1);
  n.set(Neuron::b, 1);
  n.set(Neuron::n, 1);
  n.set(Neuron::e, 1);
  n.set(Neuron::f, 1);

  const double step = 0.001;
  double simulation_time = 100;
  for (double time = 0; time < simulation_time; time += step) {
    n.step(step);
    n.add_synaptic_input(i_ext);

    std::cout << time << " " << n.get(Neuron::v) << std::endl;
  }

  return 0;
}