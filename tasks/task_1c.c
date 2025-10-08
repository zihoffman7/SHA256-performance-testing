#include "tasks.h"
#include "../sha256_util.h"
#include <math.h>

double find_collision(int N_BITS, unsigned long long *inputs_to_collision) {
  free(hash_entries);
  hash_entries = NULL;
  num_entries = 0;
  entries_capacity = 0;

  char input_buffer[64];
  unsigned char digest[SHA256_DIGEST_LENGTH];
  unsigned long long input_counter = 1;
  unsigned long long first_collision_input_counter = 0;
  uint64_t truncated_hash;

  clock_t start_time = clock();

  // Cap max iterations at 1 trillion so my computer doesn't detonate
  const unsigned long long MAX_ITERATIONS = 1000000000000;

  while (input_counter <= MAX_ITERATIONS) {
    sprintf(input_buffer, "%llu", input_counter);

    // Hash, truncate, and check for collision
    sha256_hash(input_buffer, strlen(input_buffer), digest);

    truncated_hash = truncate_hash(digest, N_BITS);

    first_collision_input_counter = check_for_collision(truncated_hash, input_counter);

    // Break if collision found
    if (first_collision_input_counter != 0) {
      break;
    }

    input_counter++;
  }

  clock_t end_time = clock();
  double time_taken = (double)(end_time - start_time) / CLOCKS_PER_SEC;

  if (first_collision_input_counter != 0) {
    *inputs_to_collision = input_counter;
  } else {
    *inputs_to_collision = 0;
    time_taken = 0.0;
  }

  return time_taken;
}

void task_1c() {
  printf("Digest Size (bits), Inputs to Collision, Time to Collision (s)\n");

  for (int N_BITS = 8; N_BITS <= 50; N_BITS += 2) {
    unsigned long long inputs = 0;
    double time_taken = 0.0;

    time_taken = find_collision(N_BITS, &inputs);

    printf("%18d, %19llu, %21.4f\n", N_BITS, inputs, time_taken);
  }

  free(hash_entries);
  hash_entries = NULL;
}
