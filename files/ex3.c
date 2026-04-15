#include <stdio.h>
#include <limits.h>
#include <sys/types.h>
#include <sys/stat.h>

int main(void) {
  char buf[PIPE_BUF];

  if (-1 == mkfifo("./fifo", S_IRUSR | S_IWUSR)) {
    perror("Failed to mkfifo()\n");
    return -1;
  }

  FILE* fifo = fopen("./fifo", "r");
  if (NULL == fifo) {
    perror("Failed to fopen()\n");
    return -1;
  }

  while (fgets(buf, PIPE_BUF, fifo)) {
    printf("%s", buf);
  }

  return 0;
}
