/*
 * A191914  Smallest number m greater than n such that the happy couples of m
 *          and n have a member in common.
 * https://oeis.org/A191914
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least m > n such that {A007966(m),A007967(m)} and
 *            {A007966(n),A007967(n)} share a member (search)
 * Range:     u8 n <= 66, u16 n <= 66, u32 n <= 66, u64 n <= 66, u128 n <= 66,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 66 (2026-11-21)
 * Helpers:   gcd_u64, isqrt_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/gcd_u64.h"
#include "../utils/isqrt_u64.h"

static uint64_t A007966_f(uint64_t N) {
  if (N == 0) return 0;
  uint64_t r = isqrt_u64(N);
  if (r * r == N) return r;

  uint64_t Pprev = 0, Qprev = 1, ak = r;
  uint64_t pm2 = 1 % N, pm1 = r % N;
  uint64_t k = 0;
  for (;;) {
    k++;
    uint64_t P = ak * Qprev - Pprev;
    uint64_t Q = (N - P * P) / Qprev;
    if (Q == Qprev) return 1;
    if (k >= 2 && P == Pprev) {
      uint64_t m = k - 1;
      uint64_t g = gcd_u64(pm2, N);
      if (g == 0) g = N;
      if (m % 2 == 1) return g;
      return N / g;
    }
    ak = (r + P) / Q;
    uint64_t pk = (uint64_t)(((unsigned __int128)ak * pm1 + pm2) % N);
    pm2 = pm1;
    pm1 = pk;
    Pprev = P;
    Qprev = Q;
  }
}

static uint64_t A007967_f(uint64_t N) {
  uint64_t r = isqrt_u64(N);
  if (r * r == N) return r;

  uint64_t M = 2 * N;
  uint64_t a0 = r;
  uint64_t m = 0, d = 1, ai = a0;
  uint64_t hm1 = 1, hm2 = 0;
  uint64_t km1 = 0, km2 = 1;
  uint64_t h = 0, k = 0;
  uint64_t i = 0;
  for (;;) {
    h = ((ai % M) * hm1 + hm2) % M;
    k = ((ai % M) * km1 + km2) % M;
    hm2 = hm1; hm1 = h;
    km2 = km1; km1 = k;
    m = d * ai - m;
    d = (N - m * m) / d;
    ai = (a0 + m) / d;
    if (ai == 2 * a0 && ((i + 1) % 2 == 0)) break;
    i++;
  }

  uint64_t y;
  if (k % 2 == 1) {
    uint64_t t = (h + 1) % M % N;
    y = gcd_u64(N, t);
  } else {
    uint64_t t = ((h + 1) % M) / 2;
    y = gcd_u64(N, t % N);
  }
  return y;
}

seq_t a(idx_t n) {
  uint64_t N = (uint64_t)n;
  uint64_t x = A007966_f(N), y = A007967_f(N);
  for (uint64_t m = N + 1;; m++) {
    uint64_t u = A007966_f(m), v = A007967_f(m);
    if (u == x || u == y || v == x || v == y) return (seq_t)m;
  }
}
