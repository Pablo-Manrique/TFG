#pragma once

#include <map>
#include <stdexcept>
#include <string>
#include <vector>

inline std::map<std::string, double> parse_args(int argc, char **argv) {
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
  return params;
}

template <typename Model>
typename Model::ConstructorArgs build_model_args(const std::map<std::string, double> &params, const std::string &prefix = "") {
  typename Model::ConstructorArgs args;
  std::vector<std::string> param_names = Neuron::ParamName();

  for (int i = 0; i < Model::n_parameters; ++i) {
    std::string key = prefix.empty() ? param_names[i] : prefix + "." + param_names[i];
    args.params[i] = params.at(key);
  }
  return args;
}
