/*
 * A045840  a(n) = A005926(n)/2.
 * https://oeis.org/A045840
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A005926(n)/2 = #{(u,v,w) in Z^3 : u,v,w == 3 (mod 4),
 *            u+v+w == 5 (mod 8), u^2+v^2+w^2 = n}; computed by enumerating u,
 *            v and solving for w
 * Range:     u8 n <= 387, u16 n <= 387, u32 n <= 387, u64 n <= 387,
 *            u128 n <= 387, big any n
 * Validated: full, pass, 388 terms through n = 387 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static long long a045840_isqrt(long long x) {
  if (x < 0) return -1;
  long long r = 0, b = 1;
  while (b * b <= x) b <<= 1;
  for (; b > 0; b >>= 1) {
    long long t = r + b;
    if (t * t <= x) r = t;
  }
  return r;
}

static int a045840_mod(long long x, long long m) {
  long long r = x % m;
  if (r < 0) r += m;
  return (int)r;
}

seq_t a(idx_t n) {
  long long N = (long long)n;
  long long r = a045840_isqrt(N);
  long long count = 0;
  for (long long u = -r; u <= r; u++) {
    if (a045840_mod(u, 4) != 3) continue;
    long long ru = N - u * u;
    if (ru < 0) continue;
    for (long long v = -r; v <= r; v++) {
      if (a045840_mod(v, 4) != 3) continue;
      long long rem = ru - v * v;
      if (rem < 0) continue;
      long long w = a045840_isqrt(rem);
      if (w * w != rem) continue;
      if (a045840_mod(w, 4) == 3 && a045840_mod(u + v + w, 8) == 5) count++;
      if (w != 0 && a045840_mod(-w, 4) == 3 && a045840_mod(u + v - w, 8) == 5) count++;
    }
  }
  return (seq_t)count;
}
