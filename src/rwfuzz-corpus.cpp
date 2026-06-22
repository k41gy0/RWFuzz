#include "rwfuzz-corpus.hpp"

void Corpus::add_config (const Config &config) {
  configs.push_back(config);
}

std::size_t Corpus::size() const {
  return configs.size();
}

bool Corpus::empty () const {
  return configs.empty();
}

Config Corpus::get_clone(std::size_t idx) const {
  return configs.at(idx).clone_for_mutation();
}
