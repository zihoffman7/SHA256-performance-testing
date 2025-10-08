#ifndef SHA256_UTIL_H
#define SHA256_UTIL_H

#include <stddef.h>
#include <stdint.h>

#define SHA256_DIGEST_LENGTH 32

void sha256_hash(const void *input, size_t input_len, unsigned char *output);
void print_digest_hex(const unsigned char *digest, size_t len);
uint64_t truncate_hash(const unsigned char *digest, int N_BITS);

#endif // SHA256_UTIL_H
