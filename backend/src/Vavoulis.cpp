#include <VavoulisModel.h>
#include <DifferentialNeuronWrapper.h>
#include <RungeKutta4.h>
#include <SystemWrapper.h>
#include <algorithm>
#include <iterator> 
#include <stdexcept>
#include <iostream>
#include "args_parse.hpp"

typedef RungeKutta4 Integrator;
typedef DifferentialNeuronWrapper<SystemWrapper<VavoulisModel<double>>, Integrator> Neuron;

int main(int argc, char **argv) {
  auto type = pop_arg(argc, argv, "type");
  auto params = parse_args(argc, argv, "type");

  std::vector<std::string> type_names = Neuron::TypeNames();
  auto it = std::find(type_names.begin(), type_names.end(), *type);
  if (it == type_names.end()) {
    throw std::runtime_error("Tipo no válido: " + *type);
  }

  params["n_type"] = static_cast<double>(std::distance(type_names.begin(), it));
  auto args = build_model_args<Neuron>(params);
  double i_ext = params.at("i_ext");

  Neuron n(args);

  // De momento, las variables no las ponemos
  n.set(Neuron::v, 0);
  n.set(Neuron::va, 1);
  n.set(Neuron::p, 1);
  n.set(Neuron::q, 1);
  n.set(Neuron::h, 1);
  n.set(Neuron::n, 1);

  const double step = 0.001;
  double simulation_time = 100;
  for (double time = 0; time < simulation_time; time += step) {
    n.step(step);
    n.add_synaptic_input(i_ext);

    std::cout << time << " " << n.get(Neuron::v) << std::endl;
  }

  return 0;
}