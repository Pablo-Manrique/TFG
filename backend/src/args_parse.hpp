#pragma once

#include <map>
#include <stdexcept>
#include <string>
#include <vector>
#include <optional>

inline std::map<std::string, double> parse_args(int argc, char **argv, const std::string &skip_key = "") {
  std::map<std::string, double> params;

  for (int i = 1; i < argc; ++i) {
    std::string arg(argv[i]);
    size_t pos = arg.find('=');
    if (pos != std::string::npos && pos > 0) {
      std::string key = arg.substr(0, pos);
      if (!skip_key.empty() && key == skip_key) continue;
      params[key] = std::stod(arg.substr(pos + 1));
    }
  }
  return params;
}

inline std::optional<std::string> pop_arg(int argc, char **argv, const std::string &key)
{
  std::string prefix = key + "=";
  for (int i = 1; i < argc; ++i)
  {
    std::string arg(argv[i]);
    if (arg.starts_with(prefix))
    {
      return arg.substr(prefix.size());
    }
  }
  return std::nullopt;
}

template <typename Model>
typename Model::ConstructorArgs build_model_args(const std::map<std::string, double> &params, const std::string &prefix = "") {
  typename Model::ConstructorArgs args;
  std::vector<std::string> param_names = Model::ParamNames();

  for (int i = 0; i < Model::n_parameters; ++i) {
    std::string key = prefix.empty() ? param_names[i] : prefix + "." + param_names[i];  
    args.params[i] = params.at(key);
  }
  return args;
}
