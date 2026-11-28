/*
 * A109462  Number of PN-equivalence classes of canalizing functions with n
 *          variables.
 * https://oeis.org/A109462
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0)=2, a(1)=3; for n>1, a(n) = 2*A000616(n-1) - 1 (OEIS index
 *            of A000616 starts at -1)
 * Range:     u8 n <= 4, u16 n <= 5, u32 n <= 6, u64 n <= 6, u128 n <= 6,
 *            big any n
 * Validated: partial, pass, 7 terms through n = 6 (2026-11-21)
 * Helpers:   gcd_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/gcd_u64.h"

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

static seq_t A000616_a(int n) {
  if (n < 0) return (seq_t)1;
  if (n > 16) return (seq_t)0;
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

seq_t a(idx_t n) {
  if (n == 0) return (seq_t)2;
  if (n == 1) return (seq_t)3;
  if (n > 17) return (seq_t)0;
  return (seq_t)2 * A000616_a((int)n - 1) - (seq_t)1;
}
