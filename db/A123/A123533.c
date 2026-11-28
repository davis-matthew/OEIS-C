/*
 * A123533  Primes in A001855.
 * https://oeis.org/A123533
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = n-th prime among the terms of A001855, where A001855(m) =
 *            m*ceil(log_2(m)) - 2^ceil(log_2(m)) + 1; found by scanning m =
 *            1, 2, 3, ... and testing each value for primality
 * Range:     u8 n <= 11, u16 n <= 521, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   is_prime_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/is_prime_seq.h"

static seq_t A001855_a(idx_t n) {
  int k = 0;
  if (n > 1) {
    idx_t p = 1;
    while (p < n) {
      p <<= 1;
      k++;
    }
  }
  seq_t pow2k = (seq_t)1 << k;
  return (seq_t)n * (seq_t)k - pow2k + 1;
}

seq_t a(idx_t n) {
  idx_t count = 0;
  idx_t m = 0;
  seq_t v = 0;
  while (count < n) {
    m++;
    v = A001855_a(m);
    if (is_prime_seq(v)) count++;
  }
  return v;
}
