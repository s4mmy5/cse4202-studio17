#include "header.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
  if (argc != 2) {
    printf("Wrong argument count\n");
    return -1;
  }

  FILE *fp = fopen(FIFO_PATH, "w");
  FILE* src_fp = fopen(argv[1], "r");
  if (NULL == fp || NULL == src_fp) {
    perror("Failed to fopen()\n");
    return -1;
  }

  char *lineptr = NULL;
  size_t size = 0;
  ssize_t in = 0;
  while (-1 != (in = getline(&lineptr, &size, src_fp))) {
    fprintf(fp, "%s", lineptr);
  }

  free(lineptr);
  fclose(fp);
  return 0;
}
