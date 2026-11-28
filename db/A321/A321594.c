/*
 * A321594  Expansion of Product_{k>0} (1 - A001055(k)*x^k).
 * https://oeis.org/A321594
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = [x^n] Product_{k=1..n} (1 - A001055(k)*x^k). A sieve
 *            finds A001055(k) for every k <= N. The truncated product is then
 *            computed with a 0/1-knapsack style DP modulo several 61-bit
 *            primes, and the residues of a(n) are combined by Garner's CRT
 *            with balanced digits. Primes are added until the n...
 * Range:     i8 n <= 49, i16 n <= 116, i32 n <= 298, i64 n <= 812,
 *            i128 n <= 2401, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   is_prime_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"
#include "../utils/is_prime_u64.h"

typedef unsigned __int128 A321594_u128;

static uint64_t *A321594_g = NULL;      /* g[k] = A001055(k), k = 1..N */
static idx_t A321594_N = 0;             /* tables cover indices 0..N */
static bool A321594_built = false;
static uint64_t **A321594_res = NULL;   /* res[i][m] = a(m) mod primes[i] */
static size_t A321594_nres = 0, A321594_capres = 0;
static uint64_t *A321594_primes = NULL;
static size_t A321594_nprimes = 0, A321594_capprimes = 0;

static uint64_t A321594_mulmod(uint64_t a, uint64_t b, uint64_t p) {
  return (uint64_t)(((A321594_u128)a * b) % p);
}

static uint64_t A321594_powmod(uint64_t b, uint64_t e, uint64_t p) {
  uint64_t r = 1 % p;
  b %= p;
  while (e) {
    if (e & 1) r = A321594_mulmod(r, b, p);
    b = A321594_mulmod(b, b, p);
    e >>= 1;
  }
  return r;
}

static uint64_t A321594_prime(size_t i) {
  while (A321594_nprimes <= i) {
    uint64_t cand;
    if (A321594_nprimes == 0) cand = (((uint64_t)1) << 61) - 1;
    else cand = A321594_primes[A321594_nprimes - 1] - 2;
    while (!is_prime_u64(cand)) cand -= 2;
    if (A321594_nprimes >= A321594_capprimes) {
      A321594_capprimes = A321594_capprimes * 2 + 16;
      A321594_primes = (uint64_t *)realloc(A321594_primes,
                                           A321594_capprimes * sizeof(uint64_t));
    }
    A321594_primes[A321594_nprimes++] = cand;
  }
  return A321594_primes[i];
}

/* a(0..N) modulo p */
static uint64_t *A321594_compute(uint64_t p) {
  idx_t N = A321594_N;
  uint64_t *R = (uint64_t *)calloc((size_t)N + 1, sizeof(uint64_t));
  R[0] = 1;
  for (idx_t k = 1; k <= N; k++) {
    uint64_t c = A321594_g[k] % p;
    if (c == 0) continue;
    if (c == 1) {
      for (idx_t m = N; m >= k; m--) {
        uint64_t x = R[m - k], y = R[m];
        R[m] = (y >= x) ? y - x : y + p - x;
      }
    } else {
      uint64_t cq = (uint64_t)((((A321594_u128)c) << 64) / p);
      for (idx_t m = N; m >= k; m--) {
        uint64_t x = R[m - k];
        uint64_t q = (uint64_t)(((A321594_u128)cq * x) >> 64);
        uint64_t t = c * x - q * p;
        if (t >= p) t -= p;
        uint64_t y = R[m];
        R[m] = (y >= t) ? y - t : y + p - t;
      }
    }
  }
  return R;
}

static void A321594_rebuild(idx_t N) {
  for (size_t i = 0; i < A321594_nres; i++) free(A321594_res[i]);
  A321594_nres = 0;
  free(A321594_g);
  A321594_g = (uint64_t *)calloc((size_t)N + 1, sizeof(uint64_t));
  A321594_g[1] = 1;
  /* after pass d, g[m] counts factorizations of m into factors <= d */
  for (idx_t d = 2; d <= N; d++)
    for (idx_t m = d; m <= N; m += d)
      A321594_g[m] += A321594_g[m / d];
  A321594_N = N;
  A321594_built = true;
}

static uint64_t *A321594_residues(size_t i) {
  while (A321594_nres <= i) {
    if (A321594_nres >= A321594_capres) {
      A321594_capres = A321594_capres * 2 + 16;
      A321594_res = (uint64_t **)realloc(A321594_res,
                                         A321594_capres * sizeof(uint64_t *));
    }
    A321594_res[A321594_nres] = A321594_compute(A321594_prime(A321594_nres));
    A321594_nres++;
  }
  return A321594_res[i];
}

seq_t a(idx_t n) {
  if (!A321594_built || n > A321594_N) {
    idx_t N = n + n / 8 + 16;
    A321594_rebuild(N);
  }
  long long *dig = NULL;
  size_t ndig = 0, capdig = 0;
  for (size_t i = 0;; i++) {
    uint64_t p = A321594_prime(i);
    uint64_t r = A321594_residues(i)[n];
    uint64_t acc = 0, pi = 1;
    for (size_t j = 0; j < ndig; j++) {
      uint64_t dj = dig[j] >= 0 ? (uint64_t)dig[j] % p
                                : p - ((uint64_t)(-dig[j]) % p);
      if (dj == p) dj = 0;
      acc = (acc + A321594_mulmod(dj, pi, p)) % p;
      pi = A321594_mulmod(pi, A321594_primes[j] % p, p);
    }
    uint64_t diff = (r + p - acc) % p;
    uint64_t u = A321594_mulmod(diff, A321594_powmod(pi, p - 2, p), p);
    long long d = (u > p / 2) ? (long long)u - (long long)p : (long long)u;
    if (i > 0 && d == 0) break;
    if (ndig >= capdig) {
      capdig = capdig * 2 + 8;
      dig = (long long *)realloc(dig, capdig * sizeof(long long));
    }
    dig[ndig++] = d;
  }
  seq_t x = (seq_t)dig[ndig - 1];
  for (size_t j = ndig - 1; j-- > 0;) {
    x = x * (seq_t)(long long)A321594_primes[j] + (seq_t)dig[j];
  }
  free(dig);
  return x;
}
