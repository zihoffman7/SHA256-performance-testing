#include "tasks/tasks.h"
#include "sha256_util.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>


int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Must provide a given task");
    return 1;
  }

  const char *task = argv[1];

  if (strcmp(task, "1a") == 0 || strcmp(task, "1b") == 0) {
    if (argc < 3) {
      fprintf(stderr, "Must provide an input string for task %s\n", task);
      return 1;
    }

    const char *input_string = argv[2];

    if (strcmp(task, "1a") == 0) {
      task_1a(input_string);
    } else {
      task_1a(input_string);
      task_1b(input_string);
    }

  } else if (strcmp(task, "1c") == 0) {
    task_1c();

  } else {
    printf("Unknown task");
    return 1;
  }

  return 0;
}


/*

OPENSSL_PATH=$(brew --prefix openssl)

gcc -O3 -march=native main.c tasks/task_1a.c tasks/task_1b.c tasks/task_1c.c sha256_util.c -o sha256_lab -I${OPENSSL_PATH}/include -L${OPENSSL_PATH}/lib -lcrypto -lm
*/
