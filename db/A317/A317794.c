/*
 * A317794  Number of non-isomorphic set-systems on n vertices with no
 *          singletons.
 * https://oeis.org/A317794
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000616(n) - A000370(n)
 * Range:     u8 n <= 4, u16 n <= 4, u32 n <= 5, u64 n <= 6, u128 n <= 7,
 *            big any n
 * Validated: partial, pass, 9 terms through n = 8 (2026-11-21)
 * Helpers:   ctz_u64, gcd_u64, totient_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/gcd_u64.h"
#include "../utils/ctz_u64.h"
#include "../utils/totient_u64.h"

/* ---------------- A000616 ---------------- */
#define A616_MS_CAP 4096

typedef struct { uint64_t len[A616_MS_CAP]; uint64_t cnt[A616_MS_CAP]; int sz; } A616_ms_t;

static int A616_g_n;
static int A616_g_mult[2][20];
static A616_ms_t A616_g_fac[2][20];
static A616_ms_t A616_g_buf[2];
static uint32_t *A616_g_big;
static size_t A616_g_words;
static uint64_t A616_g_order;

static void A616_ms_add(A616_ms_t *m, uint64_t L, uint64_t c) {
  for (int i = 0; i < m->sz; i++)
    if (m->len[i] == L) { m->cnt[i] += c; return; }
  m->len[m->sz] = L;
  m->cnt[m->sz] = c;
  m->sz++;
}

static void A616_ms_mul(const A616_ms_t *x, const A616_ms_t *y, A616_ms_t *out) {
  out->sz = 0;
  for (int i = 0; i < x->sz; i++)
    for (int j = 0; j < y->sz; j++) {
      uint64_t g = gcd_u64(x->len[i], y->len[j]);
      A616_ms_add(out, x->len[i] / g * y->len[j], x->cnt[i] * y->cnt[j] * g);
    }
}

static void A616_make_factor(int k, int s, A616_ms_t *m) {
  uint32_t size = (uint32_t)1 << k, mask = size - 1;
  bool *vis = (bool *)calloc(size, sizeof(bool));
  m->sz = 0;
  for (uint32_t st = 0; st < size; st++) {
    if (vis[st]) continue;
    uint64_t L = 0;
    uint32_t x = st;
    do {
      vis[x] = true;
      L++;
      x = ((x << 1) | (x >> (k - 1))) & mask;
      if (s) x ^= 1;
    } while (x != st);
    A616_ms_add(m, L, 1);
  }
  free(vis);
}

static void A616_big_add_at(size_t w, uint64_t x) {
  while (x && w < A616_g_words) {
    uint64_t cur = (uint64_t)A616_g_big[w] + (x & 0xffffffffULL);
    A616_g_big[w] = (uint32_t)cur;
    x = (x >> 32) + (cur >> 32);
    w++;
  }
}

static void A616_leaf(void) {
  int cur = 0;
  A616_g_buf[0].sz = 1; A616_g_buf[0].len[0] = 1; A616_g_buf[0].cnt[0] = 1;
  uint64_t cls = A616_g_order;
  for (int k = 1; k <= A616_g_n; k++)
    for (int s = 0; s < 2; s++) {
      int m = A616_g_mult[s][k];
      for (int r = 1; r <= m; r++) {
        A616_ms_mul(&A616_g_buf[cur], &A616_g_fac[s][k], &A616_g_buf[1 - cur]);
        cur = 1 - cur;
        cls /= (uint64_t)r;
        cls /= (uint64_t)(2 * k);
      }
    }
  uint64_t c = 0;
  for (int i = 0; i < A616_g_buf[cur].sz; i++) c += A616_g_buf[cur].cnt[i];
  size_t w = (size_t)(c / 32);
  int sh = (int)(c % 32);
  uint64_t lo = cls & 0xffffffffULL, hi = cls >> 32;
  A616_big_add_at(w, lo << sh);
  A616_big_add_at(w + 1, hi << sh);
}

static void A616_rec(int k, int rem) {
  if (rem == 0) {
    for (int j = k; j <= A616_g_n; j++) A616_g_mult[0][j] = A616_g_mult[1][j] = 0;
    A616_leaf();
    return;
  }
  if (k > A616_g_n) return;
  for (int m0 = 0; m0 * k <= rem; m0++)
    for (int m1 = 0; (m0 + m1) * k <= rem; m1++) {
      A616_g_mult[0][k] = m0;
      A616_g_mult[1][k] = m1;
      A616_rec(k + 1, rem - (m0 + m1) * k);
    }
}

static void A616_big_div(uint32_t d) {
  uint64_t r = 0;
  for (size_t i = A616_g_words; i-- > 0;) {
    uint64_t cur = (r << 32) | A616_g_big[i];
    A616_g_big[i] = (uint32_t)(cur / d);
    r = cur % d;
  }
}

static seq_t A616_a(idx_t n_idx) {
  if (n_idx > 16) return (seq_t)0;
  int n = (int)n_idx;
  A616_g_n = n;
  A616_g_order = (uint64_t)1 << n;
  for (int i = 2; i <= n; i++) A616_g_order *= (uint64_t)i;
  for (int k = 1; k <= n; k++) {
    A616_make_factor(k, 0, &A616_g_fac[0][k]);
    A616_make_factor(k, 1, &A616_g_fac[1][k]);
  }
  A616_g_words = (((size_t)1 << n) + 64) / 32 + 4;
  A616_g_big = (uint32_t *)calloc(A616_g_words, sizeof(uint32_t));
  A616_rec(1, n);
  for (int i = 0; i < n; i++) A616_big_div(2);
  for (int i = 2; i <= n; i++) A616_big_div((uint32_t)i);
  size_t top = A616_g_words;
  while (top > 0 && A616_g_big[top - 1] == 0) top--;
  seq_t res = (seq_t)0;
  for (size_t i = top; i-- > 0;)
    for (int b = 3; b >= 0; b--)
      res = res * (seq_t)256 + (seq_t)((A616_g_big[i] >> (8 * b)) & 0xff);
  free(A616_g_big);
  A616_g_big = NULL;
  return res;
}

/* ---------------- A000370 ---------------- */
static int A370_g_n;
static int A370_P[64], A370_Q[64];
static uint32_t *A370_BIG;
static size_t A370_BL;
static unsigned __int128 A370_FACT2;

static long long A370_fexp(uint64_t e)
{
    long long E = 0;
    int k;
    int ve = ctz_u64(e);
    for (k = 1; k <= A370_g_n; k++) {
        if (A370_P[k]) E += (long long)A370_P[k] * (long long)gcd_u64(e, (uint64_t)k);
        if (A370_Q[k]) {
            if (ve <= ctz_u64((uint64_t)k)) return -1;
            E += (long long)A370_Q[k] * (long long)gcd_u64(e, (uint64_t)k);
        }
    }
    return E;
}

static void A370_big_add_at(uint32_t v, uint64_t bit)
{
    size_t i;
    uint64_t carry;
    if (!v) return;
    i = (size_t)(bit / 32);
    carry = (uint64_t)v << (bit % 32);
    while (carry && i < A370_BL) {
        uint64_t s = (uint64_t)A370_BIG[i] + (carry & 0xffffffffULL);
        A370_BIG[i] = (uint32_t)s;
        carry = (carry >> 32) + (s >> 32);
        i++;
    }
}

static void A370_process(void)
{
    uint64_t ord = 1, e, o;
    unsigned __int128 S = 0, M;
    uint64_t C;
    int k, i, even, j;
    for (k = 1; k <= A370_g_n; k++) {
        if (A370_P[k]) ord = ord / gcd_u64(ord, (uint64_t)k) * (uint64_t)k;
        if (A370_Q[k]) ord = ord / gcd_u64(ord, (uint64_t)(2 * k)) * (uint64_t)(2 * k);
    }
    for (e = 1; e <= ord; e++) {
        if (ord % e == 0) {
            long long E = A370_fexp(e);
            if (E >= 0)
                S += (unsigned __int128)totient_u64(ord / e) << E;
        }
    }
    C = (uint64_t)(S / ord);
    o = ord;
    while (!(o & 1)) o >>= 1;
    even = (A370_fexp(o) < 0);

    M = A370_FACT2;
    for (k = 1; k <= A370_g_n; k++) {
        for (i = 2; i <= A370_P[k]; i++) M /= (unsigned)i;
        for (i = 2; i <= A370_Q[k]; i++) M /= (unsigned)i;
        for (i = 0; i < A370_P[k] + A370_Q[k]; i++) M /= (unsigned)(2 * k);
    }
    if (even) M *= 2;
    for (j = 0; j < 4; j++) {
        A370_big_add_at((uint32_t)(M & 0xffffffffu), C + 32 * (uint64_t)j);
        M >>= 32;
    }
}

static void A370_rec(int k, int r)
{
    int t, p;
    if (r == 0) { A370_process(); return; }
    if (k > r) return;
    for (t = 0; t * k <= r; t++) {
        for (p = 0; p <= t; p++) {
            A370_P[k] = p;
            A370_Q[k] = t - p;
            A370_rec(k + 1, r - t * k);
        }
    }
    A370_P[k] = 0;
    A370_Q[k] = 0;
}

static seq_t A370_a(idx_t n)
{
    int nn = (int)n, i, s;
    size_t top;
    uint64_t rem;
    seq_t r = 0;
    A370_g_n = nn;
    memset(A370_P, 0, sizeof(A370_P));
    memset(A370_Q, 0, sizeof(A370_Q));
    A370_BL = (size_t)((((uint64_t)1 << nn) + 10 * (uint64_t)nn + 64) / 32 + 8);
    A370_BIG = (uint32_t *)calloc(A370_BL, sizeof(uint32_t));
    A370_FACT2 = 1;
    for (i = 1; i <= nn; i++) A370_FACT2 *= (unsigned)(2 * i);

    A370_rec(1, nn);

    s = nn + 1;
    {
        size_t t;
        for (t = 0; t < A370_BL; t++) {
            uint32_t hi = (t + 1 < A370_BL) ? A370_BIG[t + 1] : 0;
            A370_BIG[t] = (A370_BIG[t] >> s) | (uint32_t)(((uint64_t)hi << (32 - s)) & 0xffffffffULL);
        }
    }
    for (i = 2; i <= nn; i++) {
        size_t t = A370_BL;
        rem = 0;
        while (t > 0) {
            uint64_t cur;
            t--;
            cur = (rem << 32) | A370_BIG[t];
            A370_BIG[t] = (uint32_t)(cur / (uint64_t)i);
            rem = cur % (uint64_t)i;
        }
    }
    top = A370_BL;
    while (top > 0 && A370_BIG[top - 1] == 0) top--;
    while (top > 0) {
        top--;
        r = r * (seq_t)65536;
        r = r * (seq_t)65536;
        r += (seq_t)A370_BIG[top];
    }
    free(A370_BIG);
    A370_BIG = NULL;
    return r;
}

seq_t a(idx_t n)
{
    return A616_a(n) - A370_a(n);
}
