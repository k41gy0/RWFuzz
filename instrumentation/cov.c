//clang -fsanitize-coverage=trace-pc-guard -fno-omit-frame-pointer -g target.c cov.c -o target

#include <stdint.h>
#include <stdlib.h>
#include <sys/shm.h>
#include <sanitizer/coverage_interface.h>


static uint8_t *coverage_map;
static const uint32_t MAP_SIZE = 65536;


__attribute__((constructor))
static void init_coverage(void) {
    const char *id_str = getenv("SHM_ID");
    if (!id_str) return;

    int shmid = atoi(id_str);
    void *addr = shmat(shmid, NULL, 0);
    if(addr == (void*) -1) {
        coverage_map = NULL;
        return;
    }
    coverage_map = (uint8_t *)addr;
}

void __sanitizer_cov_trace_pc_guard_init(uint32_t *start, uint32_t *stop) {
    static uint64_t N = 0;
    if (start == stop || *start) return;
    for(uint32_t *x = start; x < stop; x++) {
        *x = N++;
        if(N >= MAP_SIZE) {
            N = 1;
        }
    }
}

void __sanitizer_cov_trace_pc_guard(uint32_t *guard) {
    if (!coverage_map) return;
    if (!*guard) return;
    
    uint32_t id = *guard;

    id %= MAP_SIZE;
    coverage_map[id] = coverage_map[id] | (uint8_t) 1;
}