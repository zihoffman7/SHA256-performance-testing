#include "tasks.h"
#include "../sha256_util.h"

#include <stdio.h>
#include <string.h>

void task_1a(const char *input) {
  size_t len;
  unsigned char digest[SHA256_DIGEST_LENGTH];


  len = strlen(input);
  sha256_hash(input, len, digest);

  printf("Input: \"%s\"\n", input);
  printf("Digest: ");
  print_digest_hex(digest, SHA256_DIGEST_LENGTH);
  printf("\n");
}
