/*
 * A185242  Successive integers produced by Conway's PRIMEGAME, starting with
 *          3 rather than 2.
 * https://oeis.org/A185242
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n+1) = A203907(a(n)), a(0) = 3 (Conway's PRIMEGAME iterated
 *            from 3; state kept as prime exponents)
 * Range:     u8 n <= 2, u16 n <= 37, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

#define A185242_NP 10
static const unsigned A185242_primes[A185242_NP] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29};

static const int A185242_fr[14][A185242_NP] = {
  {0, 0, 0, -1, 0, -1, 1, 0, 0, 0},
  {1, 1, -1, 0, 0, 1, -1, 0, 0, 0},
  {0, -1, 0, 0, 0, 0, -1, 1, 0, 0},
  {-1, 0, 0, 0, 0, 0, 0, -1, 1, 0},
  {0, -1, 0, 0, -1, 0, 0, 0, 0, 1},
  {0, 0, 0, 1, 1, 0, 0, 0, 0, -1},
  {0, 0, 1, 0, 0, 0, 0, 1, -1, 0},
  {0, 0, 0, 1, 1, 0, 0, -1, 0, 0},
  {0, 0, 0, 0, 0, 0, -1, 0, 0, 0},
  {0, 0, 0, 0, 1, -1, 0, 0, 0, 0},
  {0, 0, 0, 0, -1, 1, 0, 0, 0, 0},
  {-1, 1, 1, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, -1, 0, 0, 0, 0, 0, 0},
  {0, 0, 1, 0, 1, 0, 0, 0, 0, 0}
};

static void A185242_step(const int *cur, int *nxt) {
  int i, j;
  for (i = 0; i < 14; i++) {
    int ok = 1;
    for (j = 0; j < A185242_NP; j++)
      if (cur[j] + A185242_fr[i][j] < 0) { ok = 0; break; }
    if (ok) {
      for (j = 0; j < A185242_NP; j++) nxt[j] = cur[j] + A185242_fr[i][j];
      return;
    }
  }
}

static int *A185242_cache = NULL;
static idx_t A185242_cap = 0;
static idx_t A185242_cnt = 0;

seq_t a(idx_t n) {
  seq_t r;
  int j, e;
  int *v;
  if (A185242_cache == NULL) {
    A185242_cap = 1024;
    A185242_cache = (int *)malloc((size_t)A185242_cap * A185242_NP * sizeof(int));
    for (j = 0; j < A185242_NP; j++) A185242_cache[j] = 0;
    A185242_cache[1] = 1; /* 3 = 3^1 */
    A185242_cnt = 1;
  }
  if (n >= A185242_cap) {
    idx_t newcap = A185242_cap;
    while (n >= newcap) newcap *= 2;
    A185242_cache = (int *)realloc(A185242_cache, (size_t)newcap * A185242_NP * sizeof(int));
    A185242_cap = newcap;
  }
  while (A185242_cnt <= n) {
    A185242_step(A185242_cache + (size_t)(A185242_cnt - 1) * A185242_NP,
                 A185242_cache + (size_t)A185242_cnt * A185242_NP);
    A185242_cnt++;
  }
  v = A185242_cache + (size_t)n * A185242_NP;
  r = 1;
  for (j = 0; j < A185242_NP; j++)
    for (e = 0; e < v[j]; e++) r *= A185242_primes[j];
  return r;
}
