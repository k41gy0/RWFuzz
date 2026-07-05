//clang -fsanitize-coverage=trace-pc-guard -fno-omit-frame-pointer -g target.c cov.c -o target
#include <stdio.h>
#include <stdlib.h>

int main(void) {
  char buf[0x8] = {0};
  fgets(buf, 0x8, stdin);
  if(buf[0] == 'A' && buf[3] == 'C') {
    abort();
  } else {
    //printf("Wats wrong.....?");
  }
  
  return 0;
}
