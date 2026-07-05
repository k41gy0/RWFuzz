#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <random>
#include <vector>


class Mutator {
private:
  std::random_device rd;
  std::mt19937 rng;
  std::optional<std::size_t> random_index(const std::vector<uint8_t> &buffer);
  uint8_t random_byte();
  
public:
  Mutator();
  void mutate_random(std::vector<uint8_t> &buffer);
  void mutate_xor(std::vector<uint8_t> &buffer);
  void mutate_insert(std::vector<uint8_t> &buffer);
  void mutate_delete(std::vector<uint8_t> &buffer);
  void mutate_flip(std::vector<uint8_t> &buffer);
};
