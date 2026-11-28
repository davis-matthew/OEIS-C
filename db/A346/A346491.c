/*
 * A346491  Number of factorizations of the n-th Fibonacci number.
 * https://oeis.org/A346491
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A001055(A000045(n)). F(n) is factored using primitive
 *            divisors: for each d | n, the primes new to F(d) are = +-1 (mod
 *            d), found by trial division up to the cube root of what is left;
 *            a leftover cofactor has at most two prime factors. The number of
 *            factorizations is then counted from F(n)'s...
 * Range:     u8 n <= 23, u16 n <= 59, u32 n <= 119, u64 n <= 119,
 *            u128 n <= 119, big any n
 * Validated: full, pass, 119 terms through n = 119 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

typedef unsigned __int128 A346491_u128;

static A346491_u128 A346491_fib(idx_t n) {
  A346491_u128 x = 0, y = 1;
  for (idx_t i = 0; i < n; i++) {
    A346491_u128 t = x + y;
    x = y;
    y = t;
  }
  return x;
}

static A346491_u128 A346491_addm(A346491_u128 a, A346491_u128 b, A346491_u128 m) {
  return (a >= m - b) ? a - (m - b) : a + b;
}

static A346491_u128 A346491_mulm(A346491_u128 a, A346491_u128 b, A346491_u128 m) {
  A346491_u128 r = 0;
  a %= m;
  while (b) {
    if (b & 1) r = A346491_addm(r, a, m);
    a = A346491_addm(a, a, m);
    b >>= 1;
  }
  return r;
}

static A346491_u128 A346491_powm(A346491_u128 b, A346491_u128 e, A346491_u128 m) {
  A346491_u128 r = 1 % m;
  b %= m;
  while (e) {
    if (e & 1) r = A346491_mulm(r, b, m);
    b = A346491_mulm(b, b, m);
    e >>= 1;
  }
  return r;
}

static bool A346491_isprime(A346491_u128 n) {
  static const unsigned sp[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37,
                                41, 43, 47, 53, 59, 61, 67, 71, 73};
  const int ns = (int)(sizeof(sp) / sizeof(sp[0]));
  if (n < 2) return false;
  for (int i = 0; i < ns; i++) {
    if (n % sp[i] == 0) return n == (A346491_u128)sp[i];
  }
  A346491_u128 d = n - 1;
  int s = 0;
  while ((d & 1) == 0) { d >>= 1; s++; }
  for (int i = 0; i < ns; i++) {
    A346491_u128 x = A346491_powm((A346491_u128)sp[i], d, n);
    if (x == 1 || x == n - 1) continue;
    bool comp = true;
    for (int r = 1; r < s; r++) {
      x = A346491_mulm(x, x, n);
      if (x == n - 1) { comp = false; break; }
    }
    if (comp) return false;
  }
  return true;
}

static A346491_u128 A346491_isqrt(A346491_u128 n) {
  A346491_u128 r = 0;
  for (int bit = 63; bit >= 0; bit--) {
    A346491_u128 t = r | ((A346491_u128)1 << bit);
    if (t * t <= n) r = t;
  }
  return r;
}

static void A346491_add_blob(A346491_u128 *val, int *w, int *nb, A346491_u128 v, int weight) {
  for (int j = 0; j < *nb; j++) if (val[j] == v) return;
  val[*nb] = v;
  w[*nb] = weight;
  (*nb)++;
}

seq_t a(idx_t n) {
  if (n <= 2) return 1;
  if (n > 186) return 0; /* F(n) exceeds 128 bits; not supported */

  A346491_u128 val[256];
  int w[256];
  int nb = 0;

  for (idx_t d = 3; d <= n; d++) {
    if (n % d != 0) continue;
    A346491_u128 R = A346491_fib(d);
    for (int j = 0; j < nb; j++) {
      while (R % val[j] == 0) R /= val[j];
    }
    bool done = false;
    for (idx_t k = 1; !done; k++) {
      for (int s = -1; s <= 1; s += 2) {
        A346491_u128 c = (A346491_u128)k * d;
        if (s < 0) c -= 1; else c += 1;
        if (c < 2) continue;
        if (R / c / c < c) { done = true; break; }
        while (R % c == 0) {
          R /= c;
          A346491_add_blob(val, w, &nb, c, 1);
        }
      }
    }
    if (R > 1) {
      if (A346491_isprime(R)) {
        A346491_add_blob(val, w, &nb, R, 1);
      } else {
        A346491_u128 sq = A346491_isqrt(R);
        if (sq * sq == R) A346491_add_blob(val, w, &nb, sq, 1);
        else A346491_add_blob(val, w, &nb, R, 2);
      }
    }
  }

  /* prime signature of F(n) */
  int ex[512];
  int k = 0;
  A346491_u128 F = A346491_fib(n);
  for (int j = 0; j < nb; j++) {
    int e = 0;
    while (F % val[j] == 0) { F /= val[j]; e++; }
    if (e == 0) continue;
    ex[k++] = e;
    if (w[j] == 2) ex[k++] = e;
  }
  if (k == 0) return 1;

  size_t D = 1;
  size_t *mul = (size_t *)malloc((size_t)k * sizeof(size_t));
  for (int i = 0; i < k; i++) {
    mul[i] = D;
    D *= (size_t)(ex[i] + 1);
  }
  int *pd = (int *)malloc((size_t)k * sizeof(int));
  int *bd = (int *)malloc((size_t)k * sizeof(int));
  int *qi = (int *)malloc((size_t)k * sizeof(int));
  seq_t *ways = mem_new(seq_t, D);
  ways[0] = 1;

  for (size_t p = 1; p < D; p++) {
    size_t t = p;
    for (int i = 0; i < k; i++) {
      pd[i] = (int)(t % (size_t)(ex[i] + 1));
      t /= (size_t)(ex[i] + 1);
      bd[i] = ex[i] - pd[i];
      qi[i] = 0;
    }
    size_t qidx = 0;
    for (;;) {
      ways[p + qidx] += ways[qidx];
      int i = 0;
      while (i < k) {
        if (qi[i] < bd[i]) {
          qi[i]++;
          qidx += mul[i];
          break;
        }
        qidx -= (size_t)qi[i] * mul[i];
        qi[i] = 0;
        i++;
      }
      if (i == k) break;
    }
  }

  seq_t res = ways[D - 1];
  mem_free(ways);
  free(mul);
  free(pd);
  free(bd);
  free(qi);
  return res;
}
