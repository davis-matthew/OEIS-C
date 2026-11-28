/*
 * A124128  Numbers k such that A001372(k) is prime.
 * https://oeis.org/A124128
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, less, hard, more
 * Formula:   search: k such that A001372(k) is prime, where A001372(k) =
 *            (1/k)*Sum_{i=1..k} B(i)*A001372(k-i), A001372(0) = 1, B(n) =
 *            Sum_{d|n} (n/d)*M(d), M(n) = Sum_{j=1..n} j*t(j)*S(n-j), S(n) =
 *            Sum_{j=1..n} t(j)*S(n-j), S(0) = 1, t(m+1) = (1/m)*Sum_{k=1..m}
 *            (Sum_{d|k} d*t(d))*t(m-k+1), t(1) = 1 (A000081)....
 * Range:     u8 n <= 8, u16 n <= 10, u32 n <= 10, u64 n <= 10, u128 n <= 10,
 *            big any n
 * Validated: partial, pass, 10 terms through n = 10 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>

typedef unsigned __int128 z_u128;

static uint64_t z_mulmod(uint64_t a, uint64_t b, uint64_t p) {
  return (uint64_t)(((z_u128)a * b) % p);
}

static uint64_t z_powmod(uint64_t b, uint64_t e, uint64_t p) {
  uint64_t r = 1 % p;
  b %= p;
  while (e) {
    if (e & 1) r = z_mulmod(r, b, p);
    b = z_mulmod(b, b, p);
    e >>= 1;
  }
  return r;
}

static bool z_isprime64(uint64_t n) {
  static const uint64_t sp[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
  if (n < 2) return false;
  for (int i = 0; i < 12; i++)
    if (n % sp[i] == 0) return n == sp[i];
  uint64_t d = n - 1;
  int s = 0;
  while (!(d & 1)) { d >>= 1; s++; }
  for (int i = 0; i < 12; i++) {
    uint64_t x = z_powmod(sp[i], d, n);
    if (x == 1 || x == n - 1) continue;
    bool comp = true;
    for (int r = 1; r < s; r++) {
      x = z_mulmod(x, x, n);
      if (x == n - 1) { comp = false; break; }
    }
    if (comp) return false;
  }
  return true;
}

/* residues of A001372(i), i = 0..K, modulo pr[0..m-1]; R[i*m + q] */
static void z_residues(idx_t K, int m, const uint64_t *pr, uint64_t *R) {
  size_t sz = (size_t)K + 1;
  uint64_t *buf = (uint64_t *)malloc(sizeof(uint64_t) * sz * 8);
  uint64_t *T = buf, *Bt = buf + sz, *S = buf + 2 * sz, *jT = buf + 3 * sz;
  uint64_t *M = buf + 4 * sz, *Bb = buf + 5 * sz, *A = buf + 6 * sz, *inv = buf + 7 * sz;
  for (int q = 0; q < m; q++) {
    uint64_t p = pr[q];
    memset(buf, 0, sizeof(uint64_t) * sz * 8);
    inv[1] = 1;
    for (idx_t i = 2; i <= K; i++)
      inv[i] = (p - z_mulmod(p / i, inv[p % i], p)) % p;
    S[0] = 1;
    A[0] = 1;
    R[q] = 1;
    for (idx_t i = 1; i <= K; i++) {
      uint64_t t;
      if (i == 1) {
        t = 1;
      } else {
        z_u128 acc = 0;
        for (idx_t k = 1; k < i; k++) acc += (z_u128)Bt[k] * T[i - k];
        t = z_mulmod((uint64_t)(acc % p), inv[i - 1], p);
      }
      T[i] = t;
      uint64_t jt = z_mulmod((uint64_t)(i % p), t, p);
      jT[i] = jt;
      for (idx_t mm = i; mm <= K; mm += i) {
        Bt[mm] += jt;
        if (Bt[mm] >= p) Bt[mm] -= p;
      }
      z_u128 as = 0, am = 0;
      for (idx_t j = 1; j <= i; j++) {
        uint64_t s0 = S[i - j];
        as += (z_u128)T[j] * s0;
        am += (z_u128)jT[j] * s0;
      }
      S[i] = (uint64_t)(as % p);
      M[i] = (uint64_t)(am % p);
      uint64_t mi = M[i];
      idx_t tt = 1;
      for (idx_t mm = i; mm <= K; mm += i, tt++) {
        uint64_t v = Bb[mm] + z_mulmod((uint64_t)(tt % p), mi, p);
        if (v >= p) v -= p;
        Bb[mm] = v;
      }
      z_u128 aa = 0;
      for (idx_t k = 1; k <= i; k++) aa += (z_u128)Bb[k] * A[i - k];
      A[i] = z_mulmod((uint64_t)(aa % p), inv[i], p);
      R[(size_t)i * m + q] = A[i];
    }
  }
  free(buf);
}

/* ---- multiprecision helpers (64-bit limbs) ---- */
static int z_cmp(const uint64_t *a, const uint64_t *b, int L) {
  for (int i = L - 1; i >= 0; i--)
    if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
  return 0;
}

static void z_sub(uint64_t *a, const uint64_t *b, int L) {
  uint64_t br = 0;
  for (int i = 0; i < L; i++) {
    uint64_t ai = a[i], bi = b[i];
    uint64_t d = ai - bi - br;
    br = (ai < bi || (ai == bi && br)) ? 1 : 0;
    a[i] = d;
  }
}

static void z_addmod(uint64_t *y, const uint64_t *z, const uint64_t *n, int L) {
  uint64_t c = 0;
  for (int i = 0; i < L; i++) {
    z_u128 s = (z_u128)y[i] + z[i] + c;
    y[i] = (uint64_t)s;
    c = (uint64_t)(s >> 64);
  }
  if (c || z_cmp(y, n, L) >= 0) z_sub(y, n, L);
}

static void z_mont(uint64_t *r, const uint64_t *a, const uint64_t *b,
                   const uint64_t *n, int L, uint64_t ninv, uint64_t *t) {
  memset(t, 0, sizeof(uint64_t) * (size_t)(L + 2));
  for (int i = 0; i < L; i++) {
    uint64_t C = 0;
    uint64_t bi = b[i];
    for (int j = 0; j < L; j++) {
      z_u128 z = (z_u128)a[j] * bi + t[j] + C;
      t[j] = (uint64_t)z;
      C = (uint64_t)(z >> 64);
    }
    z_u128 z = (z_u128)t[L] + C;
    t[L] = (uint64_t)z;
    t[L + 1] = (uint64_t)(z >> 64);
    uint64_t mq = t[0] * ninv;
    z = (z_u128)mq * n[0] + t[0];
    C = (uint64_t)(z >> 64);
    for (int j = 1; j < L; j++) {
      z = (z_u128)mq * n[j] + t[j] + C;
      t[j - 1] = (uint64_t)z;
      C = (uint64_t)(z >> 64);
    }
    z = (z_u128)t[L] + C;
    t[L - 1] = (uint64_t)z;
    C = (uint64_t)(z >> 64);
    t[L] = t[L + 1] + C;
  }
  if (t[L] != 0 || z_cmp(t, n, L) >= 0) z_sub(t, n, L);
  memcpy(r, t, sizeof(uint64_t) * (size_t)L);
}

/* strong probable-prime test of odd n (L >= 2 limbs) to small base b */
static bool z_sprp(const uint64_t *n, int L, unsigned b) {
  size_t sz = (size_t)L + 2;
  uint64_t *w = (uint64_t *)malloc(sizeof(uint64_t) * sz * 7);
  uint64_t *one = w, *mone = w + sz, *bR = w + 2 * sz, *y = w + 3 * sz;
  uint64_t *tmp = w + 4 * sz, *e = w + 5 * sz, *t = w + 6 * sz;
  uint64_t inv = n[0];
  for (int i = 0; i < 6; i++) inv *= 2 - n[0] * inv;
  uint64_t ninv = (uint64_t)0 - inv;
  memset(one, 0, sizeof(uint64_t) * sz);
  one[0] = 1;
  for (int i = 0; i < 64 * L; i++) {
    memcpy(tmp, one, sizeof(uint64_t) * (size_t)L);
    z_addmod(one, tmp, n, L);
  }
  memcpy(mone, n, sizeof(uint64_t) * (size_t)L);
  z_sub(mone, one, L);
  memcpy(bR, one, sizeof(uint64_t) * (size_t)L);
  for (unsigned i = 1; i < b; i++) z_addmod(bR, one, n, L);
  memcpy(e, n, sizeof(uint64_t) * (size_t)L);
  e[0] -= 1;
  int s = 0;
  while (!((e[s / 64] >> (s % 64)) & 1)) s++;
  int top = 64 * L - 1;
  while (!((e[top / 64] >> (top % 64)) & 1)) top--;
  memcpy(y, bR, sizeof(uint64_t) * (size_t)L);
  for (int bit = top - 1; bit >= s; bit--) {
    z_mont(y, y, y, n, L, ninv, t);
    if ((e[bit / 64] >> (bit % 64)) & 1) {
      memcpy(tmp, y, sizeof(uint64_t) * (size_t)L);
      for (unsigned i = 1; i < b; i++) z_addmod(y, tmp, n, L);
    }
  }
  bool res = false;
  if (z_cmp(y, one, L) == 0 || z_cmp(y, mone, L) == 0) {
    res = true;
  } else {
    for (int r = 1; r < s; r++) {
      z_mont(y, y, y, n, L, ninv, t);
      if (z_cmp(y, mone, L) == 0) { res = true; break; }
      if (z_cmp(y, one, L) == 0) break;
    }
  }
  free(w);
  return res;
}

/* ---- trial-division groups ---- */
#define Z_TD_LIM 2000
static uint32_t z_tdp[400];
static int z_tdn = 0;
static uint64_t z_gQ[400];
static int z_gs[401];
static int z_gn = 0;

static void z_init_td(void) {
  if (z_tdn) return;
  static unsigned char comp[Z_TD_LIM];
  for (int i = 2; i < Z_TD_LIM; i++) {
    if (comp[i]) continue;
    z_tdp[z_tdn++] = (uint32_t)i;
    for (int j = i * i; j < Z_TD_LIM; j += i) comp[j] = 1;
  }
  uint64_t prod = 1;
  z_gs[0] = 0;
  for (int i = 0; i < z_tdn; i++) {
    uint64_t q = z_tdp[i];
    if (prod > UINT64_MAX / q) {
      z_gQ[z_gn] = prod;
      z_gs[++z_gn] = i;
      prod = 1;
    }
    prod *= q;
  }
  z_gQ[z_gn] = prod;
  z_gs[++z_gn] = z_tdn;
}

static bool z_bigprime(const uint64_t *x, int L) {
  while (L > 0 && x[L - 1] == 0) L--;
  if (L == 0) return false;
  if (L == 1) return z_isprime64(x[0]);
  for (int g = 0; g < z_gn; g++) {
    uint64_t Q = z_gQ[g], r = 0;
    for (int l = L - 1; l >= 0; l--)
      r = (uint64_t)((((z_u128)r) << 64 | x[l]) % Q);
    for (int i = z_gs[g]; i < z_gs[g + 1]; i++)
      if (r % z_tdp[i] == 0) return false;
  }
  if (!z_sprp(x, L, 2)) return false;
  return z_sprp(x, L, 3);
}

/* ---- driver ---- */
static idx_t z_K = 0;
static unsigned char *z_isp = NULL;
static idx_t *z_terms = NULL;
static idx_t z_cnt = 0, z_cap = 0;
static idx_t z_scan = 0;

static bool z_extend(void) {
  idx_t K = z_K ? z_K * 2 : 64;
  if (K > 32768) return false;
  z_init_td();
  int bl = 0;
  while (((idx_t)1 << bl) <= K) bl++;
  int pb = (128 - bl) / 2;
  if (pb > 62) pb = 62;
  size_t bits = (size_t)K * 8 / 5 + 64;
  int m = (int)(bits / (size_t)(pb - 1)) + 1;
  uint64_t *pr = (uint64_t *)malloc(sizeof(uint64_t) * (size_t)m);
  uint64_t c = ((uint64_t)1 << pb) - 1;
  for (int q = 0; q < m; c -= 2)
    if (z_isprime64(c)) pr[q++] = c;
  uint64_t *R = (uint64_t *)malloc(sizeof(uint64_t) * ((size_t)K + 1) * (size_t)m);
  z_residues(K, m, pr, R);
  uint64_t *ip = (uint64_t *)malloc(sizeof(uint64_t) * (size_t)m * (size_t)m);
  for (int i = 0; i < m; i++)
    for (int j = i + 1; j < m; j++)
      ip[(size_t)i * m + j] = z_powmod(pr[i] % pr[j], pr[j] - 2, pr[j]);
  z_isp = (unsigned char *)realloc(z_isp, (size_t)K + 1);
  uint64_t *v = (uint64_t *)malloc(sizeof(uint64_t) * (size_t)m);
  uint64_t *x = (uint64_t *)malloc(sizeof(uint64_t) * ((size_t)m + 2));
  for (idx_t k = z_K + 1; k <= K; k++) {
    const uint64_t *r = R + (size_t)k * m;
    for (int j = 0; j < m; j++) {
      uint64_t pj = pr[j], t = r[j];
      for (int i = 0; i < j; i++) {
        uint64_t vv = v[i] % pj;
        t = t + pj - vv;
        if (t >= pj) t -= pj;
        t = z_mulmod(t, ip[(size_t)i * m + j], pj);
      }
      v[j] = t;
    }
    int L = 1;
    x[0] = v[m - 1];
    for (int i = m - 2; i >= 0; i--) {
      uint64_t carry = v[i];
      for (int l = 0; l < L; l++) {
        z_u128 z = (z_u128)x[l] * pr[i] + carry;
        x[l] = (uint64_t)z;
        carry = (uint64_t)(z >> 64);
      }
      if (carry) x[L++] = carry;
    }
    z_isp[k] = z_bigprime(x, L) ? 1 : 0;
  }
  free(x);
  free(v);
  free(ip);
  free(R);
  free(pr);
  z_K = K;
  return true;
}

seq_t a(idx_t n) {
  if (n < 1) return 0;
  while (z_cnt < n) {
    if (z_scan >= z_K) {
      if (!z_extend()) return 0;
    }
    z_scan++;
    if (z_isp[z_scan]) {
      if (z_cnt == z_cap) {
        z_cap = z_cap ? z_cap * 2 : 32;
        z_terms = (idx_t *)realloc(z_terms, sizeof(idx_t) * (size_t)z_cap);
      }
      z_terms[z_cnt++] = z_scan;
    }
  }
  return (seq_t)z_terms[n - 1];
}
