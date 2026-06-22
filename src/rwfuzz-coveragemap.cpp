#include "rwfuzz-coveragemap.hpp"

#include <csignal>
#include <cstdlib>
#include <cstring>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <cstdint>
#include <iosfwd>
#include <iostream>
#include <ostream>
#include <sys/types.h>
#include <vector>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/stat.h>

CoverageMap::CoverageMap() {
  shmid = shmget(IPC_PRIVATE, MAP_SIZE, IPC_CREAT | IPC_EXCL | S_IRUSR | S_IWUSR);
  if (shmid == -1) {
    std::cerr << "shmget() failed" << std::endl;
    exit(1);
  }
  
  void *addr = shmat(shmid, nullptr, 0);
  if (addr == reinterpret_cast<uint8_t *>(-1)) {
    std::cerr << "shmat() failed" << std::endl;
  }
  ptr = static_cast<uint8_t *>(addr);
  std::memset(ptr, 0, MAP_SIZE);
}

int CoverageMap::get_shmid() {
  return shmid;
}

void CoverageMap::clear() {
  std::memset(ptr, 0, MAP_SIZE);
}

void CoverageMap::delete_map() {
  if (ptr != nullptr) {
    if (shmdt(ptr) < 0) {
      std::cerr << "shmdt(ptr) failed" << std::endl;
      exit(1);
    }
    ptr = nullptr;
  }
  if (shmid > -1) {
    if (shmctl(shmid, IPC_RMID, nullptr)) {
      std::cerr << "shmctl(IPC_RMID) failed" << std::endl;
      exit(1);
    }
    shmid = 0;
  }
}

bool CoverageMap::compare_maps(std::vector<uint8_t> &virginmap) {
  bool newcovrage = false;

  for (int i = 0; i < MAP_SIZE; i++) {
    if (ptr[i] && virginmap[i]) {
      newcovrage = true;
      virginmap[i] = 0;
      std::cerr << "[+]cov++" << std::endl;
    }
  }
    
  return newcovrage;
}

