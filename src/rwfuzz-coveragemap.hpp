#pragma once

#include <cstdint>
#include <vector>

#define MAP_SIZE 65536

class CoverageMap {
private:
  int shmid = -1;
  uint8_t *ptr = nullptr;

public:
  CoverageMap();
  int get_shmid();
  void clear();
  void delete_map();
  bool compare_maps(std::vector<uint8_t> &virginmap);
};
