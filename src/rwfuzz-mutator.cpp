#include "rwfuzz-mutator.hpp"

std::optional<std::size_t> Mutator::random_index(const std::vector<uint8_t> &buffer) {
  if (buffer.empty()) {
    return std::nullopt;
  }

  std::uniform_int_distribution<int> dist(0, buffer.size() - 1);
  return dist(rng);
}

uint8_t Mutator::random_byte() {
  std::uniform_int_distribution<int> dist(0, 255);
  return static_cast<uint8_t>(dist(rng));
}

Mutator::Mutator(): rng(rd()) {}
  
void Mutator::mutate_random(std::vector<uint8_t> &buffer) {
  std::optional<std::size_t> idx = random_index(buffer);
  if(!idx) {
    return;
  }
  buffer[idx.value()] = random_byte();
}

void Mutator::mutate_xor(std::vector<uint8_t> &buffer) {
  std::optional<std::size_t> idx = random_index(buffer);
  if(!idx) {
    return;
  }
  buffer[idx.value()] ^= random_byte();
}

void Mutator::mutate_insert(std::vector<uint8_t> &buffer) {
  std::optional<std::size_t> idx = random_index(buffer);
  if(!idx) {
    buffer.insert(buffer.begin(), random_byte());
    return;
  }
  buffer.insert(buffer.begin() + static_cast<std::ptrdiff_t>(idx.value()), random_byte());
}

void Mutator::mutate_delete(std::vector<uint8_t> &buffer) {
  std::optional<std::size_t> idx = random_index(buffer);
  if(!idx) {
    return;
  }
  buffer.erase(buffer.begin() + static_cast<std::ptrdiff_t>(idx.value()));
}

void Mutator::mutate_flip(std::vector<uint8_t> &buffer) {
  std::optional<std::size_t> idx = random_index(buffer);
  if(!idx) {
    return;
  }
  buffer[idx.value()] ^= 0xff;
}
