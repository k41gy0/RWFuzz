#include "options.hpp"
#include "rwfuzz-coveragemap.hpp"
#include "rwfuzz-config.hpp"
#include "rwfuzz-corpus.hpp"

#include <csignal>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <ios>
#include <sys/types.h>
#include <sys/wait.h>
#include <system_error>
#include <unistd.h>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iosfwd>
#include <iostream>
#include <optional>
#include <ostream>
#include <random>
#include <string>
#include <CLI/CLI.hpp>
#include <sys/types.h>
#include <vector>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/stat.h>


class Scheduler {
private:
  std::size_t idx = 0;

public:
  Config schedule(Corpus &corpus) {
    if (corpus.empty()) {
      std::cerr << "[!]Corpus is empty!!" << std::endl;
      exit(1);
    }

    if (idx >= corpus.size()) {
      idx = 0;
    }
    
    Config config = corpus.get_clone(idx);
    idx++;

    return config;
  }
};

class Mutator {
private:
  std::random_device rd;
  std::mt19937 rng;

  std::optional<std::size_t> random_index(const std::vector<uint8_t> &buffer) {
    if (buffer.empty()) {
      return std::nullopt;
    }

    std::uniform_int_distribution<int> dist(0, buffer.size() - 1);
    return dist(rng);
  }

  uint8_t random_byte() {
    std::uniform_int_distribution<int> dist(0, 255);
    return static_cast<uint8_t>(dist(rng));
  }
  
public:
  Mutator(): rng(rd()) {}
  
  void mutate_random(std::vector<uint8_t> &buffer) {
    std::optional<std::size_t> idx = random_index(buffer);
    if(!idx) {
      return;
    }
    buffer[idx.value()] = random_byte();
  }

  void mutate_xor(std::vector<uint8_t> &buffer) {
    std::optional<std::size_t> idx = random_index(buffer);
    if(!idx) {
      return;
    }
    buffer[idx.value()] ^= random_byte();
  }

  void mutate_insert(std::vector<uint8_t> &buffer) {
    std::optional<std::size_t> idx = random_index(buffer);
    if(!idx) {
      buffer.insert(buffer.begin(), random_byte());
      return;
    }
    buffer.insert(buffer.begin() + static_cast<std::ptrdiff_t>(idx.value()), random_byte());
  }

  void mutate_delete(std::vector<uint8_t> &buffer) {
    std::optional<std::size_t> idx = random_index(buffer);
    if(!idx) {
      return;
    }
    buffer.erase(buffer.begin() + static_cast<std::ptrdiff_t>(idx.value()));
  }

  void mutate_flip(std::vector<uint8_t> &buffer) {
    std::optional<std::size_t> idx = random_index(buffer);
    if(!idx) {
      return;
    }
    buffer[idx.value()] ^= 0xff;
  }
};

void input_gen(Config &config) {
  std::random_device rd;
  std::mt19937 rng(rd());

  Mutator mutator;
  
  std::uniform_int_distribution<int> dist(0,4);
  switch (dist(rng)) {
  case 0:
    //xor
    mutator.mutate_xor(config.mutation_seed());
    break;
  case 1:
    //random
    mutator.mutate_random(config.mutation_seed());
    break;
  case 2:
    //insert
    mutator.mutate_insert(config.mutation_seed());
    break;
  case 3:
    //delete
    mutator.mutate_delete(config.mutation_seed());
    break;
  case 4:
    //flip
    mutator.mutate_flip(config.mutation_seed());
    break;
  default:
    std::cerr << "something wrong...." << std::endl;
    break;
  }
}

int run_target(const Options &opt, const std::vector<uint8_t> &input, int shmid) {
  int pipefd[2];

  if (pipe(pipefd) < 0) {
    std::cerr << "pipe() failed" << std::endl;
    return -1;
  }
  
  pid_t pid = fork();
  if (pid < 0) {
    std::cerr << "fork() failed" << std::endl;
    close(pipefd[0]);
    close(pipefd[1]);
    return -1;
  }
  
  if (pid == 0) {
    //target

    close(pipefd[1]);

    if (dup2(pipefd[0], STDIN_FILENO) < 0) {
      std::cerr << "dup2() failed" << std::endl;
      exit(1);
    }

    close(pipefd[0]);

    char *const argv[] = {
      const_cast<char *>(opt.target_path.c_str()),
      nullptr
    };

    std::string shmid_str = std::to_string(shmid);
    if (setenv("SHM_ID", shmid_str.c_str(), 1) < 0) {
      std::cerr << "setenv() failed" << std::endl;
      exit(1);
    }
    
    execvp(argv[0], argv);

    std::cerr << "execvp() fail" << std::endl;
    exit(1);
    
  } else {
    //parent

    close(pipefd[0]);

    const std::uint8_t *data = input.data();
    std::size_t size = input.size();

    while (size > 0) {
      size_t written = write(pipefd[1], data, size);
      if (written < 0) {
	std::cerr << "write() failed" << std::endl;
	int _status;
	waitpid(pid, &_status, 0);
	close(pipefd[1]);
	return -1;
      }
      size -= written;
      data += written;
    }
    
    close(pipefd[1]);
    
    int status = 0;
    if (waitpid(pid, &status, 0) < 0) {
      std::cerr << "waitpid() failed" << std::endl;
      return -1;
    }

    return status;
  }
  
}

bool bug_oracle(int status) {
  if (!WIFSIGNALED(status)) {
    return false;
  }

  int sig = WTERMSIG(status);

  switch(sig) {
  case SIGSEGV:
  case SIGABRT:
  case SIGBUS:
  case SIGKILL:
  case SIGILL:
  case SIGFPE:
    return true;
  default:
    return false;
  }
}

bool save_file(const std::filesystem::path &dir, const std::string& filename, const std::vector<uint8_t> &data) {
  std::error_code ec;
  
  std::filesystem::create_directories(dir, ec);
  if (ec) {
    std::cerr << "create_directory() failed" << std::endl;
    return false;
  }

  std::filesystem::path path = dir / filename;

  std::ofstream ofs(path, std::ios::binary);
  if (!ofs) {
    std::cerr << "std::ofs failed" << std::endl;
    return false;
  }

  if (!data.empty()) {
    ofs.write(reinterpret_cast<const char *>(data.data()), static_cast<std::streamsize>(data.size()));
    if (!ofs) {
      std::cerr << "write() failed" << std::endl;
      return false;
    }
  }
  return true;
}

bool input_eval(const Options &opt, const Config &config, int shmid) {
  static int count = 0;
  
  int status = run_target(opt, config.ref_seed(), shmid);

  bool result = bug_oracle(status);

  if (result) {
    //TODO save the crash input
    std::cout << "crash!!" << std::endl;
    std::string filename = "crash_" + std::to_string(count);
    if (!save_file(opt.output_dir, filename, config.ref_seed())) {
      std::cerr << "failed to save file" << std::endl;
    }
    exit(0); //fixme
  }
  std::cout << "fuzz..." << count << std::endl;
  count++;
  return result;
}

void preprocess(Corpus &corpus, const Options &opt, CoverageMap &coveragemap, std::vector<uint8_t> &virginmap) {
  Config tmp;
  tmp.read_config(opt.seed_dir);

  coveragemap.clear();
  input_eval(opt, tmp, coveragemap.get_shmid());
  bool _cov = coveragemap.compare_maps(virginmap);
  
  corpus.add_config(tmp);
}

int main(int argc, char const **argv) {
  CLI::App app{"RWFuzz"};
  Options opt;

  setup_options(app, opt);
  CLI11_PARSE(app, argc, argv);
  
  CoverageMap coveragemap;
  std::vector<uint8_t> virginmap(MAP_SIZE, 0xff);

  Corpus corpus;
  Scheduler scheduler;
  
  //preprocess & init seed eval
  preprocess(corpus, opt, coveragemap, virginmap);
  while(1) {
    //timeout
    
    
    //schedule
    std::optional<Config> next = scheduler.schedule(corpus);
    if(!next) {
      std::cerr << "queue is empty!" << std::endl;
      exit(1);
    }
    Config config = next.value();
    
    //input_gen mutation
    input_gen(config);
    
    //input_eval
    coveragemap.clear();
    input_eval(opt, config, coveragemap.get_shmid());
    
    //conf_update feedback&update
    bool has_new_cov = coveragemap.compare_maps(virginmap);
    if (has_new_cov) {
      corpus.add_config(config);
    }
  }

  
  
  return 0;
}
