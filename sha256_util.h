#ifndef SHA256_UTIL_H
#define SHA256_UTIL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>
#include <openssl/evp.h>

#define SHA256_DIGEST_LENGTH 32 // size of output


typedef struct {
  uint64_t truncated_hash_value;
  unsigned long long input_counter;
} HashEntry;

extern HashEntry *hash_entries;
extern size_t num_entries;
extern size_t entries_capacity;

void sha256_hash(const char *input, size_t input_len, unsigned char *output);
void print_digest_hex(const unsigned char *digest, size_t len);
uint64_t truncate_hash(const unsigned char *digest, int N_BITS);
unsigned long long check_for_collision(uint64_t hash_value, unsigned long long current_input_counter);

#endif
