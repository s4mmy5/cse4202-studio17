#include "header.h"
#include <stdio.h>
#include <limits.h>
#include <sys/types.h>
#include <sys/stat.h>

int main(void) {
  char buf[PIPE_BUF];

  if (-1 == mkfifo(FIFO_PATH, S_IRUSR | S_IWUSR)) {
    perror("Failed to mkfifo()\n");
    return -1;
  }

  FILE* fd = fopen(FIFO_PATH, "r");
  FILE* w_fd = fopen(FIFO_PATH, "w");
  if (NULL == fd || NULL == w_fd) {
    perror("Failed to fopen()\n");
    return -1;
  }

  int ret = 0;
  int in = 0;
  while ((ret = fscanf(fd, "%d", &in)) != EOF) {
    if (ret > 0) printf("Old value=%2.d, New Value=%2.d\n", in, in*2);
  }

  fclose(fd);
  fclose(w_fd);
  return 0;
}
