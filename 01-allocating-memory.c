#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <sys/mman.h>

#define N 10

int main(void) {
  int *xs;
  int i;

  if ((xs=mmap(NULL, N * sizeof(int), PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0)) == MAP_FAILED) {
    perror("mmap");
    exit(EXIT_FAILURE);
  }

  assert(N > 1);
  xs[0] = 0;
  xs[1] = 1;

  for (i = 2; i < N; ++i) {
    xs[i] = xs[i-1] + xs[i-2];
  }

  for (i = 0; i < N; ++i) {
    fprintf(stdout, "%d ", xs[i]);
  }

  if (munmap(xs, N * sizeof(int)) == -1) {
    perror("munmap");
    exit(EXIT_FAILURE);
  }

  exit(EXIT_SUCCESS);
}
