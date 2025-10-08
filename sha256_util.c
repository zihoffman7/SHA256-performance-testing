#include "sha256_util.h"

HashEntry *hash_entries = NULL;
size_t num_entries = 0;
size_t entries_capacity = 0;

/*
Compute SHA256 hash
*/
void sha256_hash(const char *input, size_t input_len, unsigned char *output) {
  EVP_MD_CTX *mdctx;
  const EVP_MD *md = EVP_sha256();
  unsigned int md_len;

  // Allocate and initialize structure for the hash to compute
  mdctx = EVP_MD_CTX_new();

  // Verify structure creation
  if (mdctx == NULL) {
    fprintf(stderr, "Error with creating EVP_MD_CTX\n");
    return;
  }

  // Compute the hash, and fail if any of the three steps give an error
  if (
       EVP_DigestInit_ex(mdctx, md, NULL) != 1
    || EVP_DigestUpdate(mdctx, input, input_len) != 1
    || EVP_DigestFinal_ex(mdctx, output, &md_len) != 1
  ) {
    fprintf(stderr, "Hash operation failed\n");
    EVP_MD_CTX_free(mdctx);
    return;
  }

  EVP_MD_CTX_free(mdctx);
}


/*
Print the hexadecimal contents of binary digest
*/
void print_digest_hex(const unsigned char *digest, size_t len) {
  for (size_t i = 0; i < len; i++) {
    printf("%02x", digest[i]);
  }
  printf("\n");
}

/*
Extract the first N_BITS from the digest
*/
uint64_t truncate_hash(const unsigned char *digest, int N_BITS) {
  // Validate N_BITS
  if (N_BITS > 64) {
    fprintf(stderr, "N_BITS (%d) too large for 64 bit integer\n", N_BITS);
    exit(1);
  }
  if (N_BITS < 1) {
    return 0;
  }


  uint64_t truncated_value = 0;
  int current_bits = 0;

  // Iterate through 8 bytes (64 bits) until N_BITS has been reached
  for (int i = 0; i < 8 && current_bits < N_BITS; i++) {
    int bits_to_take = N_BITS - current_bits;

    // Take whole byte if current_bits + 8 <= N_BITS
    // Otherwise mask to extract N_BITS - current_bits
    if (bits_to_take >= 8) {
      truncated_value <<= 8;
      truncated_value |= digest[i];
      current_bits += 8;
    }
    else {
      uint64_t mask = ((1ULL << bits_to_take) - 1) << (8 - bits_to_take);
      uint64_t partial = (digest[i] & mask) >> (8 - bits_to_take);
      truncated_value <<= bits_to_take;
      truncated_value |= partial;
      current_bits += bits_to_take;
    }
  }

  return truncated_value;
}


/*
Check for collision, and add to array
*/
unsigned long long check_for_collision(uint64_t hash_value, unsigned long long current_input_counter) {
  // Iterate through all existing entries, attempting to find collisions
  for (size_t i = 0; i < num_entries; i++) {
    if (hash_entries[i].truncated_hash_value == hash_value) {
      return hash_entries[i].input_counter;
    }
  }

  // If no collision, allocate space and add to array
  if (num_entries >= entries_capacity) {
    entries_capacity = entries_capacity == 0 ? 1024 : entries_capacity * 2;
    HashEntry *temp = realloc(hash_entries, entries_capacity * sizeof(HashEntry));
    if (temp == NULL) {
      fprintf(stderr, "Memory allocation error\n");
      exit(1);
    }
    hash_entries = temp;
  }

  hash_entries[num_entries].truncated_hash_value = hash_value;
  hash_entries[num_entries].input_counter = current_input_counter;
  num_entries++;

  return 0;
}
