#pragma once
#include "rwfuzz-config.hpp"
#include "rwfuzz-corpus.hpp"

#include <cstddef>


class Scheduler {
private:
  std::size_t idx = 0;
  int count = 0;
  
public:
  Config schedule(Corpus &corpus);
};
