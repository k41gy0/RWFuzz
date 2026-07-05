#pragma once

#include <cstdint>
#include <string>
#include <vector>


class Config {
private:
  std::vector<uint8_t> seed;

public:
  bool read_config(const std::string& path);
  std::vector<uint8_t>& mutation_seed();
  const std::vector<std::uint8_t>& ref_seed() const;
  Config clone_for_mutation() const;
};
