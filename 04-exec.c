#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
  char *filepath, *buf;
  int fd;
  size_t size;
  struct stat statbuf;

  if (argc < 2) {
    fputs("File path expected!\n", stderr);
    exit(EXIT_FAILURE);
  }

  filepath = argv[1];
  if ((fd=open(filepath, O_RDWR)) == -1) {
    perror("open");
    exit(EXIT_FAILURE);
  }

  if (fstat(fd, &statbuf) == -1) {
    perror("fstat");
    exit(EXIT_FAILURE);
  }
  size = (long unsigned) statbuf.st_size;
 
  if ((buf=mmap(NULL, size, PROT_READ | PROT_EXEC, MAP_PRIVATE, fd, 0)) == MAP_FAILED) {
    perror("mmap");
    exit(EXIT_FAILURE);
  }

  ((void (*)(void)) buf)();

  fputs("We are back!\n", stdout);

  if (munmap(buf, size) == -1) {
    perror("munmap");
    exit(EXIT_FAILURE);
  }


  if (close(fd) != 0) {
    perror("close");
    exit(EXIT_FAILURE);
  }

  exit(EXIT_SUCCESS);
}
