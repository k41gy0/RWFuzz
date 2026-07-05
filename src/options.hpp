#pragma once

#include <string>

namespace CLI {
  class App;
}

struct Options {
  std::string seed_dir;
  std::string output_dir;
  std::string target_path;

  int timeout_ms = 1000;
};

void setup_options(CLI::App& app, Options& opt);
