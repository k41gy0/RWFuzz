#include "options.hpp"

#include <CLI/CLI.hpp>

void setup_options(CLI::App &app, Options &opt) {
  app.add_option("--input", opt.seed_dir, "Seed input directory")
    ->required();
    //->check(CLI::ExistingDirectory);

  app.add_option("--output", opt.output_dir, "output directory")
    ->required();

  app.add_option("--target", opt.target_path, "target binary path")
    ->required();

  app.add_option("--timeout", opt.timeout_ms, "timeout in ms")
    ->default_val(1000);
}
