#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/mman.h>

#define N 10

int main(void) {
  int child_pid, wstatus, i;
  int *xs;

  if ((xs=mmap(NULL, sizeof(int) * N, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0)) == MAP_FAILED) {
    perror("mmap");
    exit(EXIT_FAILURE);
  }


  for (i = 0; i < N; ++i) {
    xs[i] = i + 1;
  }

  switch (child_pid = fork()) {
  case -1:
    perror("fork");
    exit(EXIT_FAILURE);
    break;

  case 0: // child
    for (i = 0; i < N / 2; ++i) {
      xs[i] = xs[i] ^ xs[N-i-1];
      xs[N-i-1] = xs[i] ^ xs[N-i-1];
      xs[i] = xs[i] ^ xs[N-i-1];
    }

    fputs("Child:\t", stdout);
    for (i = 0; i < N; ++i) {
      fprintf(stdout, "%d ", xs[i]);
    }
    fputc('\n', stdout);
    break;

  default: // parent
    if (waitpid(child_pid, &wstatus, 0) != child_pid) {
      perror("waitid");
      exit(EXIT_FAILURE);
    }
    if (!WIFEXITED(wstatus)) {
      fputs("Child process didn't exit as expected\n", stderr);
    }

    fputs("Parent:\t", stdout);
    for (i = 0; i < N; ++i) {
      fprintf(stdout, "%d ", xs[i]);
    }
    fputc('\n', stdout);

    break;
  };


  if (munmap(xs, sizeof(int) * N) == -1) {
    perror("munmap");
    exit(EXIT_FAILURE);
  }

  exit(EXIT_SUCCESS);

}
