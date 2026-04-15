#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <limits.h>

int main(void) {
  char buf[PIPE_BUF];
  int pipefd[2];

  if (-1 == pipe(pipefd)) {
    perror("Failed pipe()\n");
    return -1;
  }

  switch (fork()) {
  case -1:
    perror("Failed fork()\n");
    return -1;
  case 0: // child
    close(pipefd[0]);
    FILE * write_end = fdopen(pipefd[1], "w");
    fprintf(write_end, "This is my message from the child\n");
    return 0;
  default: // parent
    close(pipefd[1]);
    FILE * read_end = fdopen(pipefd[0], "r");
    while (fgets(buf, PIPE_BUF, read_end) != NULL) printf("This what I received: %s", buf);
    wait(NULL);
    return 0;
  }

  return 0;
}
