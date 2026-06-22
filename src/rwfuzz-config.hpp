#pragma once

#include <csignal>
#include <cstdlib>
#include <cstring>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <cstdint>
#include <string>
#include <CLI/CLI.hpp>
#include <sys/types.h>
#include <vector>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/stat.h>


class Config {
private:
  std::vector<uint8_t> seed;

public:
  bool read_config(const std::string& path);
  std::vector<uint8_t>& mutation_seed();
  const std::vector<std::uint8_t>& ref_seed() const;
  Config clone_for_mutation() const;
};
