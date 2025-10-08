#include "tasks.h"
#include "../sha256_util.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void task_1b(const char *input) {
  size_t len1 = strlen(input);

  unsigned char digest[SHA256_DIGEST_LENGTH];

  char *input2 = malloc(len1 + 1);
  if (input2 == NULL) {
    fprintf(stderr, "Bad memory allocation\n");
    return;
  }

  strcpy(input2, input);

  input2[0] = input2[0] ^ 0x01;

  sha256_hash(input2, len1, digest);

  printf("Input: \"%s\"\n", input2);
  printf("Digest: ");
  print_digest_hex(digest, SHA256_DIGEST_LENGTH);
  printf("\n");

  free(input2);
}
