#include "header.h"
#include <stdio.h>

int main(void) {
  FILE* fp = fopen(FIFO_PATH, "w");
  if (NULL == fp) {
    perror("Failed to fopen()\n");
    return -1;
  }

  for (int i=1; i < MAX; i+=2) {
    fprintf(fp, "%d ", i);
  }

  fclose(fp);
  return 0;
}
