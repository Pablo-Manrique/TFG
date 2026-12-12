#include <HodgkinHuxleyModel.h>
#include <DifferentialNeuronWrapper.h>
#include <RungeKutta4.h>
#include <SystemWrapper.h>
#include <iostream>
#include "cli_parser.hpp"

typedef RungeKutta4 Integrator;
typedef DifferentialNeuronWrapper<SystemWrapper<HodgkinHuxleyModel<double>>, Integrator> Neuron;

int main(int argc, char **argv) {
  auto params = parse_cli_args(argc, argv);

  auto args = build_model_args<Neuron>(params);
  double i_ext = params.at("i_ext");

  Neuron n(args);

  // De momento, las variables no las ponemos
  n.set(Neuron::v, -80);
  n.set(Neuron::m, 0.1);
  n.set(Neuron::n, 0.7);
  n.set(Neuron::h, 0.01);

  const double step = 0.001;
  double simulation_time = 100;
  for (double time = 0; time < simulation_time; time += step) {
    n.step(step);
    n.add_synaptic_input(i_ext);

    std::cout << time << " " << n.get(Neuron::v) << std::endl;
  }

  return 0;
}