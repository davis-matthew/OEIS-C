/*
 * A095900  a(n) = A004001(10^n).
 * https://oeis.org/A095900
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A004001(10^n), where A004001(m) = A004001(A004001(m-1)) +
 *            A004001(m-A004001(m-1)), A004001(1) = A004001(2) = 1. Method: in
 *            A004001, the number of times each value v appears (A051135) has
 *            a tree structure. The counts for values in (2^j, 2^(j+1)] are
 *            made from the counts for (2^(j-1), 2^j]:...
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 9, u64 n <= 19, u128 n <= 30,
 *            big any n
 * Validated: full, pass, 31 terms through n = 30 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A095900_pas = NULL;  /* Pascal table, (A095900_M) x (A095900_M) */
static long long A095900_M = 0;

static void A095900_build_pascal(long long M) {
  if (M <= A095900_M) return;
  if (A095900_pas) mem_free(A095900_pas);
  A095900_pas = mem_new(seq_t, (size_t)(M * M));
  for (long long i = 0; i < M; i++) {
    A095900_pas[i * M + 0] = 1;
    for (long long j = 1; j <= i; j++) {
      A095900_pas[i * M + j] = A095900_pas[(i - 1) * M + j - 1];
      if (j <= i - 1) A095900_pas[i * M + j] += A095900_pas[(i - 1) * M + j];
    }
  }
  A095900_M = M;
}

static seq_t A095900_C(long long nn, long long r) {
  if (r < 0 || r > nn) return 0;
  return A095900_pas[nn * A095900_M + r];
}

/* Non-spine node with count v at tree level L; target level K.
   Returns true when the search stops inside this subtree. */
static bool A095900_process(long long v, long long L, long long K, seq_t *R, seq_t *cnt) {
  long long d = K - L;
  seq_t W = A095900_C(v + d, d + 1);
  if (W < *R) {
    *cnt += A095900_C(v + d - 1, d);
    *R -= W;
    return false;
  }
  if (d == 0) return true;
  for (long long j = 1; j <= v; j++)
    if (A095900_process(j, L + 1, K, R, cnt)) return true;
  return true;
}

/* A004001(N) for N >= 1 */
static seq_t A095900_hc(seq_t N) {
  if (N <= 2) return 1;
  seq_t p = 1;
  long long k = 0;
  while (N - p > p) { p *= 2; k++; }  /* p = 2^k < N <= 2^(k+1) */
  long long K = k - 1;                 /* tree level holding values (2^(k-1), 2^k] */
  seq_t R = N - p;
  seq_t cnt = 0;
  A095900_build_pascal(K + 6);
  bool done = false;
  for (long long L = 0; L < K && !done; L++) {
    long long v = L + 2;               /* spine node count at level L */
    for (long long j = 1; j <= v - 1; j++) {
      if (A095900_process(j, L + 1, K, &R, &cnt)) { done = true; break; }
    }
  }
  return (seq_t)1 + p / 2 + cnt;
}

seq_t a(idx_t n) {
  seq_t N = 1;
  for (idx_t i = 0; i < n; i++) N *= 10;
  return A095900_hc(N);
}
