#include "rwfuzz-scheduler.hpp"

#include <cstdlib>
#include <iostream>

Config Scheduler::schedule(Corpus &corpus) {
  count++;
  if (corpus.empty()) {
    std::cerr << "[!]Corpus is empty!!" << std::endl;
    exit(1);
  }

  if (idx >= corpus.size()) {
    idx = 0;
  }

  Config config = corpus.get_clone(idx, count);
  idx++;

  return config;
}
