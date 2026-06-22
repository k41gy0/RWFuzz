#include "rwfuzz-config.hpp"

#include <csignal>
#include <cstdlib>
#include <cstring>
#include <ios>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iosfwd>
#include <iostream>
#include <string>
#include <CLI/CLI.hpp>
#include <sys/types.h>
#include <vector>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/stat.h>

bool Config::read_config(const std::string& path) {
  std::ifstream ifs(path, std::ios::binary);
  if (!ifs) {
    return false;
  }

  ifs.seekg(0, std::ios::end);
  const std::streampos size = ifs.tellg();
  if (size < 0) {
    return false;
  }

  ifs.seekg(0, std::ios::beg);

  seed.resize(static_cast<std::size_t>(size));

  if (!seed.empty()) { 
    ifs.read(reinterpret_cast<char *>(seed.data()), size);
    if (!ifs) {
      seed.clear();
      return false;
    }
  }

  return true;
}

std::vector<uint8_t>& Config::mutation_seed() {
  return seed;
}

const std::vector<std::uint8_t>& Config::ref_seed() const {
  return seed;
}

Config Config::clone_for_mutation() const {
  Config child;
  child.seed = seed;
  return child;
}
