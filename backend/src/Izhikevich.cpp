#include <IntegratedSystemWrapper.h>
#include <RungeKutta4.h>
#include <IzhikevichSystemWrapper.h>
#include <iostream>
#include "cli_parser.hpp"

typedef RungeKutta4 Integrator;
typedef IntegratedSystemWrapper<IzhikevichSystemWrapper<float>, Integrator> Neuron;


int main(int argc, char **argv) {
  auto params = parse_cli_args(argc, argv);

  auto args = build_model_args<Neuron>(params);
  double i_ext = params.at("i_ext");

  Neuron n(args);

  // De momento, las variables no las ponemos
  n.set(Neuron::v, -65.0f);
  n.set(Neuron::u, static_cast<float>(params.at("b")) * -65.0f);

  const double step = 0.001;
  double simulation_time = 100;
  for (double time = 0; time < simulation_time; time += step) {
    n.step(step);
    n.add_synaptic_input(i_ext);

    std::cout << time << " " << n.get(Neuron::v) << std::endl;
  }

  return 0;
}