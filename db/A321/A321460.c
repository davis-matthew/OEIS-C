/*
 * A321460  Expansion of Product_{k>0} (1 - x^k)^A001055(k).
 * https://oeis.org/A321460
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   G.f.: Product_{k>0} (1 - x^k)^A001055(k). Bigint (C++) build:
 *            a(0) = 1, a(n) = -(1/n) * Sum_{k=1..n} b(k)*a(n-k), where b(k) =
 *            Sum_{d|k} d*A001055(d). Native (C) build: the product is
 *            expanded directly, working modulo 2^128, so every term that fits
 *            in seq_t comes out exact
 * Range:     i8 n <= 88, i16 n <= 278, i32 n <= 819, i64 n <= 2721,
 *            i128 n <= 8913, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

/* f[m] = A001055(m) for m = 1..N (unordered factorizations, knapsack over factors) */
static uint64_t *A321460_fact_counts(idx_t N) {
  idx_t i, j;
  uint64_t *f = (uint64_t *)calloc((size_t)(N + 1), sizeof(uint64_t));
  if (N >= 1) f[1] = 1;
  for (i = 2; i <= N; i++)
    for (j = i; j <= N; j += i)
      f[j] += f[j / i];
  return f;
}

#ifdef __cplusplus

static seq_t *A321460_A = NULL;
static idx_t A321460_acnt = 0, A321460_acap = 0;
static int64_t *A321460_B = NULL;
static idx_t A321460_bN = 0;

static void A321460_build_b(idx_t N) {
  idx_t d, m;
  uint64_t *f = A321460_fact_counts(N);
  int64_t *B = (int64_t *)calloc((size_t)(N + 1), sizeof(int64_t));
  for (d = 1; d <= N; d++) {
    int64_t w = (int64_t)d * (int64_t)f[d];
    for (m = d; m <= N; m += d) B[m] += w;
  }
  free(f);
  if (A321460_B) free(A321460_B);
  A321460_B = B;
  A321460_bN = N;
}

seq_t a(idx_t n) {
  idx_t m, k;
  if (n < A321460_acnt) return A321460_A[n];
  if (n > A321460_bN) {
    idx_t N = 2 * A321460_bN;
    if (N < 1024) N = 1024;
    if (N > 10000 && n <= 10000) N = 10000;
    if (N < n) N = n;
    A321460_build_b(N);
  }
  if (n + 1 > A321460_acap) {
    idx_t cap = A321460_bN + 1;
    A321460_A = mem_resize(seq_t, A321460_A, cap);
    A321460_acap = cap;
  }
  if (A321460_acnt == 0) {
    A321460_A[0] = 1;
    A321460_acnt = 1;
  }
  for (m = A321460_acnt; m <= n; m++) {
    seq_t s = 0;
    for (k = 1; k <= m; k++) {
      int64_t bk = A321460_B[k];
      if (bk) s += (seq_t)bk * A321460_A[m - k];
    }
    A321460_A[m] = -(s / (seq_t)m);
    A321460_acnt = m + 1;
  }
  return A321460_A[n];
}

#else

typedef unsigned __int128 A321460_u128;

static A321460_u128 *A321460_P = NULL;
static idx_t A321460_cnt = 0;

static void A321460_build(idx_t N) {
  idx_t j, k, n, r;
  uint64_t *f = A321460_fact_counts(N);
  A321460_u128 *P = (A321460_u128 *)calloc((size_t)(N + 1), sizeof(A321460_u128));
  A321460_u128 *C = (A321460_u128 *)calloc((size_t)(N + 1), sizeof(A321460_u128));

  P[0] = 1;
  for (k = 1; k <= N; k++) {
    uint64_t e = f[k];
    idx_t J = N / k;
    if (e < J) J = (idx_t)e;
    if (J == 0) continue;
    if (e == 1) {
      for (n = N; n >= k; n--) P[n] -= P[n - k];
      continue;
    }
    /* binomial(e, j) mod 2^128, j = 0..J, via Pascal's triangle */
    C[0] = 1;
    for (j = 1; j <= J; j++) C[j] = 0;
    for (r = 1; r <= e; r++) {
      idx_t top = r < J ? r : J;
      for (j = top; j >= 1; j--) C[j] += C[j - 1];
    }
    for (j = 1; j <= J; j += 2) C[j] = (A321460_u128)0 - C[j];
    for (n = N; n >= k; n--) {
      A321460_u128 s = P[n];
      idx_t mm = k;
      for (j = 1; j <= J && mm <= n; j++, mm += k) s += C[j] * P[n - mm];
      P[n] = s;
    }
  }

  free(f);
  free(C);
  if (A321460_P) free(A321460_P);
  A321460_P = P;
  A321460_cnt = N + 1;
}

seq_t a(idx_t n) {
  if (n >= A321460_cnt) {
    idx_t N = A321460_cnt ? 2 * (A321460_cnt - 1) : 1024;
    if (N < 1024) N = 1024;
    if (N > 10000 && n <= 10000) N = 10000;
    if (N < n) N = n;
    A321460_build(N);
  }
  return (seq_t)(__int128)A321460_P[n];
}

#endif
