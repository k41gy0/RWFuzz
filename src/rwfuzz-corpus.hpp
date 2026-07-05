#pragma once

#include "rwfuzz-config.hpp"

#include <cstddef>
#include <vector>

class Corpus {
private:
  std::vector<Config> configs;

public:
  void add_config (const Config &config);
  std::size_t size() const;
  bool empty () const;
  Config get_clone(std::size_t idx, int clone_id) const;
};
