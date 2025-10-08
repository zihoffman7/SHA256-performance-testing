#include "tasks.h"
#include "../sha256_util.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <inttypes.h>
#include <errno.h>

typedef struct {
  uint64_t *keys;           // truncated keys
  unsigned long long *vals; // input_counter
  uint8_t *occ;             // occupancy bytes: 0 unset, 1 set
  size_t cap;               // capacity (power of two)
  size_t mask;              // cap - 1
  size_t size;              // number of entries
} HashTable;

// Initialize hashtable with capacity 2^initial_pow
static void ht_init(HashTable *ht, size_t initial_pow2) {
  size_t cap = 1ULL << initial_pow2;
  ht->cap = cap;
  ht->mask = cap - 1;
  ht->size = 0;
  // Allocate memory for keys, vals
  ht->keys = (uint64_t *)malloc(cap * sizeof(uint64_t));
  ht->vals = (unsigned long long *)malloc(cap * sizeof(unsigned long long));

  // Reset all occupancy bytes
  ht->occ  = (uint8_t *)calloc(cap, sizeof(uint8_t));

  if (!ht->keys || !ht->vals || !ht->occ) {
    fprintf(stderr, "allocation failed for hashtable init\n");
    exit(1);
  }
}

// Free everything
static void ht_free(HashTable *ht) {
  free(ht->keys);
  free(ht->vals);
  free(ht->occ);
  ht->keys = NULL;
  ht->vals = NULL;
  ht->occ = NULL;
  ht->cap = ht->mask = ht->size = 0;
}

// Resize hashtableto new exponent
static void ht_resize(HashTable *ht, size_t new_pow2) {
  HashTable new_ht;
  ht_init(&new_ht, new_pow2);

  // Copy all old data to populate new table
  for (size_t i = 0; i < ht->cap; ++i) {
    if (ht->occ[i]) {
      uint64_t k = ht->keys[i];
      unsigned long long v = ht->vals[i];

      size_t idx = ( (k * 11400714819323198485ull) ) & new_ht.mask;
      // Ensure no collisions with the copy
      while (new_ht.occ[idx]) {
        idx = (idx + 1) & new_ht.mask;
      }
      new_ht.occ[idx] = 1;
      new_ht.keys[idx] = k;
      new_ht.vals[idx] = v;
      new_ht.size++;
    }
  }

  // Replace old table
  ht_free(ht);
  *ht = new_ht;
}

// Insert value unless already present
static unsigned long long ht_find_or_insert(HashTable *ht, uint64_t key, unsigned long long value_to_insert_if_missing) {
  // resize hashtable if random threshold met
  if (ht->size * 10 >= ht->cap * 6) {
    size_t new_pow = 0;
    size_t temp = ht->cap;

    // Find new exponent to resize
    while (temp >>= 1) {
      ++new_pow;
    }
    // double the current capacity
    ht_resize(ht, new_pow + 1);
  }

  size_t idx = ( (key * 11400714819323198485ull) ) & ht->mask;
  while (1) {
    // Insert to empty slot
    if (!ht->occ[idx]) {
      ht->occ[idx] = 1;
      ht->keys[idx] = key;
      ht->vals[idx] = value_to_insert_if_missing;
      ht->size++;
      return 0ULL;
    }
    // Collision found
    else if (ht->keys[idx] == key) {
      return ht->vals[idx];
    }
    // Slot taken, find new key
    else {
      idx = (idx + 1) & ht->mask;
    }
  }
}

// Timer function, I didn't write this
static double timespec_diff_seconds(const struct timespec *start, const struct timespec *end) {
  time_t sec = end->tv_sec - start->tv_sec;
  long nsec = end->tv_nsec - start->tv_nsec;
  if (nsec < 0) {
    sec -= 1;
    nsec += 1000000000L;
  }
  return (double)sec + (double)nsec / 1e9;
}

double find_collision(int N_BITS, unsigned long long *inputs_to_collision) {
  if (N_BITS <= 0 || N_BITS > 64) {
    fprintf(stderr, "find_collision: N_BITS must be between 1 and 64 (got %d). Skipping.\n", N_BITS);
    *inputs_to_collision = 0;
    return 0.0;
  }

  struct timespec t0, t1;
  if (clock_gettime(CLOCK_MONOTONIC, &t0) != 0) {
    perror("clock_gettime");
    *inputs_to_collision = 0;
    return 0.0;
  }

  unsigned char digest[SHA256_DIGEST_LENGTH];

  HashTable ht;
  // Initialize hashtable with exponent 12
  ht_init(&ht, 12);

  unsigned long long input_counter = 1ULL;
  const unsigned long long MAX_ITERATIONS = 1000000000000ULL; // 1e12

  while (input_counter <= MAX_ITERATIONS) {
    sha256_hash(&input_counter, sizeof(input_counter), digest);

    uint64_t truncated = truncate_hash(digest, N_BITS);

    // Attempt to insert, unless collision found
    unsigned long long prev = ht_find_or_insert(&ht, truncated, input_counter);
    if (prev != 0ULL) {
      if (clock_gettime(CLOCK_MONOTONIC, &t1) != 0) {
        perror("clock_gettime");
      }
      *inputs_to_collision = input_counter;
      double elapsed = timespec_diff_seconds(&t0, &t1);
      ht_free(&ht);
      return elapsed;
    }

    ++input_counter;
  }
  if (clock_gettime(CLOCK_MONOTONIC, &t1) != 0) {
    perror("clock_gettime");
  }
  *inputs_to_collision = 0ULL;
  double elapsed = timespec_diff_seconds(&t0, &t1);
  ht_free(&ht);
  return 0.0;
}

void task_1c(void) {
  printf("Digest Size (bits), Inputs to Collision, Time to Collision (s)\n");
  for (int N_BITS = 8; N_BITS <= 50; N_BITS += 2) {
    unsigned long long inputs = 0ULL;
    double time_taken = find_collision(N_BITS, &inputs);
    printf("%18d, %19llu, %21.4f\n", N_BITS, inputs, time_taken);
    fflush(stdout);
  }
}
