#include "sha256_util.h"
#include <openssl/sha.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void sha256_hash(const void *input, size_t input_len, unsigned char *output) {
  if (SHA256((const unsigned char *)input, input_len, output) == NULL) {
    fprintf(stderr, "SHA256 failed\n");
    memset(output, 0, SHA256_DIGEST_LENGTH);
  }
}

void print_digest_hex(const unsigned char *digest, size_t len) {
  for (size_t i = 0; i < len; ++i) {
    printf("%02x", digest[i]);
  }
  printf("\n");
}

uint64_t truncate_hash(const unsigned char *digest, int N_BITS) {
  int nbytes = (N_BITS + 7) / 8;
  uint64_t be = 0;
  for (int i = 0; i < nbytes && i < 8; i++) {
    be = (be << 8) | digest[i];
  }
  return be >> ((nbytes * 8) - N_BITS);
}
