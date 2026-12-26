#include <BistableRulkovMapModel.h>
#include <DifferentialNeuronWrapper.h>
#include <RungeKutta4.h>
#include <SystemWrapper.h>
#include <iostream>
#include "args_parse.hpp"

typedef RungeKutta4 Integrator;
typedef DifferentialNeuronWrapper<SystemWrapper<BistableRulkovMapModel<double>>, Integrator> Neuron;

int main(int argc, char **argv) {
  auto params = parse_args(argc, argv);

  auto args = build_model_args<Neuron>(params);
  double i_ext = params.at("i_ext");

  Neuron n(args);

  // De momento, las variables no las ponemos
  n.set(Neuron::x, 0.0);
  n.set(Neuron::y, 0.0);
  n.set(Neuron::sigma, 0.0);

  const double step = 0.001;
  double simulation_time = 100;
  for (double time = 0; time < simulation_time; time += step) {
    n.step(step);
    n.add_synaptic_input(i_ext);

    std::cout << time << " " << n.get(Neuron::x) << std::endl;
  }

  return 0;
}