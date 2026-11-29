#include <DifferentialNeuronWrapper.h>
#include <HodgkinHuxleyModel.h>
#include <RungeKutta4.h>
#include <SystemWrapper.h>
#include <iostream>
#include <map>
#include <string>
#include <vector>

typedef RungeKutta4 Integrator;
typedef DifferentialNeuronWrapper<SystemWrapper<HodgkinHuxleyModel<double>>, Integrator>
    Neuron;

void parse_args(int argc, char **argv, Neuron::ConstructorArgs &args, double &i_ext) {
  std::map<std::string, double> params;

  for (int i = 1; i < argc; ++i) {
    std::string arg(argv[i]);
    size_t pos = arg.find('=');
    if (pos != std::string::npos) {
      std::string key = arg.substr(0, pos);
      double val = std::stod(arg.substr(pos + 1));
      params[key] = val;
    }
  }

  args.params[Neuron::cm]  = params.at("cm");
  args.params[Neuron::vna] = params.at("vna");
  args.params[Neuron::vk]  = params.at("vk");
  args.params[Neuron::vl]  = params.at("vl");
  args.params[Neuron::gna] = params.at("gna");
  args.params[Neuron::gk]  = params.at("gk");
  args.params[Neuron::gl]  = params.at("gl");

  i_ext = params.at("i_ext");
}

int main(int argc, char **argv) {
  Neuron::ConstructorArgs args;
  double i_ext;

  parse_args(argc, argv, args, i_ext);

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