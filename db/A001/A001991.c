/*
 * A001991  Class numbers associated with terms of A001990.
 * https://oeis.org/A001991
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = ClassNumber(-8*A001990(n)); A001990(n) is found by a
 *            wheel-filtered search over primes == 5 (mod 8), and the class
 *            number is computed by counting the reduced forms (a, 2k, c) with
 *            a*c = k^2 + 2m, where a <= sqrt(8m/3) and the roots of k^2 ==
 *            -2m (mod a) come from CRT over prime powers
 * Range:     u8 n <= 14, u16 n <= 28, u32 n <= 35, u64 n <= 35, u128 n <= 35,
 *            big any n
 * Validated: partial, pass, 35 terms through n = 35 (2026-11-21)
 * Helpers:   is_prime_u64, isqrt_u64, modinv, mulmod, powmod_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/is_prime_u64.h"
#include "../utils/mulmod.h"
#include "../utils/powmod_u64.h"
#include "../utils/isqrt_u64.h"
#include "../utils/modinv.h"

static int a1990_need(uint32_t q) { return (q % 8 == 5 || q % 8 == 7) ? 1 : 0; }

static uint32_t *a1990_pr = 0;
static size_t a1990_npr = 0;
static unsigned char **a1990_tab = 0;
static size_t a1990_tabcap = 0;

static void a1990_primes(size_t need) {
  uint64_t bound = 64;
  if (a1990_npr >= need) return;
  for (;;) {
    unsigned char *s = (unsigned char *)calloc((size_t)bound + 1, 1);
    size_t cnt = 0;
    uint64_t i, j;
    for (i = 2; i * i <= bound; i++)
      if (!s[i])
        for (j = i * i; j <= bound; j += i) s[j] = 1;
    for (i = 3; i <= bound; i += 2) if (!s[i]) cnt++;
    if (cnt >= need) {
      free(a1990_pr);
      a1990_pr = (uint32_t *)malloc(cnt * sizeof(uint32_t));
      a1990_npr = 0;
      for (i = 3; i <= bound; i += 2) if (!s[i]) a1990_pr[a1990_npr++] = (uint32_t)i;
      free(s);
      break;
    }
    free(s);
    bound *= 2;
  }
  if (a1990_tabcap < a1990_npr) {
    unsigned char **t = (unsigned char **)calloc(a1990_npr, sizeof(unsigned char *));
    if (a1990_tab) {
      memcpy(t, a1990_tab, a1990_tabcap * sizeof(unsigned char *));
      free(a1990_tab);
    }
    a1990_tab = t;
    a1990_tabcap = a1990_npr;
  }
}

static unsigned char *a1990_table(size_t i) {
  if (!a1990_tab[i]) {
    uint32_t q = a1990_pr[i], x;
    unsigned char *sq = (unsigned char *)calloc(q, 1);
    unsigned char *t = (unsigned char *)calloc(q, 1);
    int need = a1990_need(q);
    for (x = 1; x < q; x++) sq[(uint64_t)x * x % q] = 1;
    for (x = 1; x < q; x++) t[x] = (sq[x] == need) ? 1 : 0;
    free(sq);
    a1990_tab[i] = t;
  }
  return a1990_tab[i];
}

static bool a1990_ok(uint64_t c, size_t i) {
  uint32_t q = a1990_pr[i];
  if (q < 8192) return a1990_table(i)[c % q] != 0;
  {
    uint64_t r = c % q, l;
    if (r == 0) return false;
    l = powmod_u64(r, (q - 1) / 2, q);
    return (l == 1) == (a1990_need(q) == 1);
  }
}

static uint64_t *a1990_wheel = 0;
static size_t a1990_wn = 0;
static size_t a1990_ww = 0;
static uint64_t a1990_M = 0;

static void a1990_build_wheel(size_t w) {
  uint64_t M = 8, r;
  size_t i, cap = 16;
  if (a1990_wheel && a1990_ww == w) return;
  for (i = 0; i < w; i++) M *= a1990_pr[i];
  free(a1990_wheel);
  a1990_wheel = (uint64_t *)malloc(cap * sizeof(uint64_t));
  a1990_wn = 0;
  for (r = 5; r < M; r += 8) {
    bool good = true;
    for (i = 0; i < w && good; i++) good = a1990_ok(r, i);
    if (good) {
      if (a1990_wn == cap) {
        cap *= 2;
        a1990_wheel = (uint64_t *)realloc(a1990_wheel, cap * sizeof(uint64_t));
      }
      a1990_wheel[a1990_wn++] = r;
    }
  }
  a1990_ww = w;
  a1990_M = M;
}

#define A1990_CACHE 4096
static uint64_t a1990_cache[A1990_CACHE];

static uint64_t A001990_a(uint64_t n) {
  size_t np = (size_t)n, w, i, j;
  uint64_t lo = 0, k;
  uint64_t m;
  if (n < A1990_CACHE && a1990_cache[n]) return a1990_cache[n];
  for (m = (n < A1990_CACHE ? n : A1990_CACHE); m > 1; m--) {
    if (a1990_cache[m - 1]) { lo = a1990_cache[m - 1]; break; }
  }
  a1990_primes(np);
  w = np < 7 ? np : 7;
  a1990_build_wheel(w);
  for (k = lo / a1990_M;; k++) {
    for (j = 0; j < a1990_wn; j++) {
      uint64_t c = k * a1990_M + a1990_wheel[j];
      bool good = true;
      if (c < lo) continue;
      for (i = w; i < np && good; i++) good = a1990_ok(c, i);
      if (good && is_prime_u64(c)) {
        if (n < A1990_CACHE) a1990_cache[n] = c;
        return c;
      }
    }
  }
}

/* SHARED_HELPER: square root modulo an odd prime (Tonelli-Shanks), t must be a QR */
static uint64_t a1991_sqrtmod(uint64_t t, uint64_t p) {
  uint64_t Q, z, c, tt, R, Mx, i, x, b;
  t %= p;
  if (t == 0) return 0;
  if (p % 4 == 3) return powmod_u64(t, (p + 1) / 4, p);
  Q = p - 1; Mx = 0;
  while (Q % 2 == 0) { Q /= 2; Mx++; }
  z = 2;
  while (powmod_u64(z, (p - 1) / 2, p) != p - 1) z++;
  c = powmod_u64(z, Q, p);
  tt = powmod_u64(t, Q, p);
  R = powmod_u64(t, (Q + 1) / 2, p);
  while (tt != 1) {
    i = 0; x = tt;
    while (x != 1) { x = mulmod(x, x, p); i++; }
    b = c;
    { uint64_t j; for (j = 0; j + i + 1 < Mx; j++) b = mulmod(b, b, p); }
    Mx = i;
    c = mulmod(b, b, p);
    tt = mulmod(tt, c, p);
    R = mulmod(R, b, p);
  }
  return R;
}

/* class number h(-8m) for prime m == 5 (mod 8): count reduced forms (a,2k,c) */
static uint64_t a1991_classno(uint64_t m) {
  uint64_t A, a, count = 0, m2 = 2 * m;
  uint32_t *spf, *root;
  uint64_t bufA[1024], bufB[1024];
  A = isqrt_u64(8 * m / 3) + 1;
  while (3 * A * A > 8 * m) A--;
  spf = (uint32_t *)calloc((size_t)A + 2, sizeof(uint32_t));
  root = (uint32_t *)calloc((size_t)A + 2, sizeof(uint32_t));
  {
    uint64_t i, j;
    for (i = 2; i <= A; i++)
      if (!spf[i]) {
        for (j = i; j <= A; j += i) if (!spf[j]) spf[j] = (uint32_t)i;
        if (i > 2) {
          uint64_t t = (i - m2 % i) % i;
          if (t != 0 && powmod_u64(t, (i - 1) / 2, i) == 1)
            root[i] = (uint32_t)a1991_sqrtmod(t, i);
        }
      }
  }
  for (a = 1; a <= A; a++) {
    uint64_t x = a, M = 1, *cur = bufA, *nxt = bufB;
    size_t nr = 1, idx;
    bool ok = true;
    cur[0] = 0;
    if (x % 2 == 0) {
      x /= 2;
      if (x % 2 == 0) continue;
      M = 2; cur[0] = 0;
    }
    while (x > 1) {
      uint64_t p = spf[x], q = 1, r, pj;
      int e = 0, j;
      while (x % p == 0) { x /= p; q *= p; e++; }
      r = root[p];
      if (r == 0) { ok = false; break; }
      pj = p;
      for (j = 1; j < e; j++) {
        uint64_t pj2 = pj * p, f, inv;
        f = ((r * r) % pj2 + m2 % pj2) % pj2;
        inv = modinv((2 * r) % pj2, pj2);
        r = (r + pj2 - (f * inv) % pj2) % pj2;
        pj = pj2;
      }
      {
        uint64_t r2s[2], inv = 0;
        size_t nn = 0, s;
        int t;
        r2s[0] = r; r2s[1] = (q - r) % q;
        if (M > 1) inv = modinv(M % q, q);
        for (s = 0; s < nr; s++)
          for (t = 0; t < 2; t++) {
            uint64_t r1 = cur[s], v;
            if (M == 1) v = r2s[t];
            else v = r1 + M * ((((r2s[t] + q - r1 % q) % q) * inv) % q);
            nxt[nn++] = v;
          }
        { uint64_t *tmp = cur; cur = nxt; nxt = tmp; }
        nr = nn;
        M *= q;
      }
    }
    if (!ok) continue;
    for (idx = 0; idx < nr; idx++) {
      uint64_t r = cur[idx] % a, kabs, N;
      bool neg = false;
      if (2 * r <= a) kabs = r;
      else { kabs = a - r; neg = true; }
      N = kabs * kabs + m2;
      if (N < a * a) continue;
      if (N == a * a && neg) continue;
      count++;
    }
  }
  free(spf);
  free(root);
  return count;
}

#define A1991_CACHE 4096
static uint64_t a1991_cache[A1991_CACHE];

seq_t a(idx_t n) {
  uint64_t m, h;
  if (n < A1991_CACHE && a1991_cache[n]) return (seq_t)a1991_cache[n];
  m = A001990_a((uint64_t)n);
  h = a1991_classno(m);
  if (n < A1991_CACHE) a1991_cache[n] = h;
  return (seq_t)h;
}
