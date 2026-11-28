/*
 * A124933  Number of prime divisors (counted with multiplicity) of number of
 *          endofunctions on n points (A001372).
 * https://oeis.org/A124933
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Omega(A001372(n)) = A001222(A001372(n)), where A001372(n)
 *            = (1/n)*Sum_{k=1..n} B(k)*A001372(n-k), A001372(0) = 1, B(n) =
 *            Sum_{d|n} (n/d)*M(d), M(n) = Sum_{j=1..n} j*t(j)*S(n-j), S =
 *            1/(1-T(x)), t = A000081 (t(m+1) = (1/m)*Sum_{k=1..m} (Sum_{d|k}
 *            d*t(d))*t(m-k+1), t(1) = 1). A001372(n) is c...
 * Range:     u8 n <= 99, u16 n <= 99, u32 n <= 99, u64 n <= 99, u128 n <= 99,
 *            big any n
 * Validated: partial, pass, 100 terms through n = 99 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <string.h>
#include <stdbool.h>

typedef uint64_t qu64;
typedef unsigned __int128 qu128;
#define QNL 9
#define QLIM 301
typedef struct { qu64 w[QNL]; } qbig;
typedef struct { qbig X, Z; } qpt;
typedef struct { qbig n; int k; qu64 ninv; qbig r2, one; } qmctx;

/* ---------------- plain multiprecision ---------------- */
static void qb_zero(qbig *a) { memset(a, 0, sizeof(*a)); }
static void qb_set(qbig *a, qu64 v) { qb_zero(a); a->w[0] = v; }
static int qb_len(const qbig *a) { int k = QNL; while (k > 0 && a->w[k - 1] == 0) k--; return k; }
static int qb_cmp(const qbig *a, const qbig *b) {
  for (int i = QNL - 1; i >= 0; i--)
    if (a->w[i] != b->w[i]) return a->w[i] < b->w[i] ? -1 : 1;
  return 0;
}
static bool qb_is1(const qbig *a) {
  if (a->w[0] != 1) return false;
  for (int i = 1; i < QNL; i++) if (a->w[i]) return false;
  return true;
}
static void qb_add(qbig *r, const qbig *a, const qbig *b) {
  qu64 c = 0;
  for (int i = 0; i < QNL; i++) {
    qu128 s = (qu128)a->w[i] + b->w[i] + c;
    r->w[i] = (qu64)s; c = (qu64)(s >> 64);
  }
}
static void qb_sub(qbig *r, const qbig *a, const qbig *b) {
  qu64 br = 0;
  for (int i = 0; i < QNL; i++) {
    qu64 x = a->w[i], y = b->w[i];
    qu64 d = x - y; qu64 b1 = x < y;
    qu64 d2 = d - br; qu64 b2 = d < br;
    r->w[i] = d2; br = b1 | b2;
  }
}
static void qb_mulsmall(qbig *r, const qbig *a, qu64 s) {
  qu64 c = 0;
  for (int i = 0; i < QNL; i++) {
    qu128 p = (qu128)a->w[i] * s + c;
    r->w[i] = (qu64)p; c = (qu64)(p >> 64);
  }
}
static void qb_mul(qbig *r, const qbig *a, const qbig *b) {
  qu64 t[QNL];
  memset(t, 0, sizeof t);
  int la = qb_len(a), lb = qb_len(b);
  for (int i = 0; i < la; i++) {
    qu64 c = 0;
    for (int j = 0; j < lb && i + j < QNL; j++) {
      qu128 p = (qu128)a->w[i] * b->w[j] + t[i + j] + c;
      t[i + j] = (qu64)p; c = (qu64)(p >> 64);
    }
    if (i + lb < QNL) t[i + lb] += c;
  }
  memcpy(r->w, t, sizeof t);
}
static qu64 qb_divsmall(qbig *q, const qbig *a, qu64 s) {
  qu64 rem = 0;
  int L = qb_len(a);
  for (int i = QNL - 1; i >= L; i--) q->w[i] = 0;
  for (int i = L - 1; i >= 0; i--) {
    qu128 cur = ((qu128)rem << 64) | a->w[i];
    q->w[i] = (qu64)(cur / s);
    rem = (qu64)(cur % s);
  }
  return rem;
}
static void qb_shr1(qbig *a) {
  for (int i = 0; i < QNL - 1; i++) a->w[i] = (a->w[i] >> 1) | (a->w[i + 1] << 63);
  a->w[QNL - 1] >>= 1;
}
static void qb_shl1(qbig *a) {
  for (int i = QNL - 1; i > 0; i--) a->w[i] = (a->w[i] << 1) | (a->w[i - 1] >> 63);
  a->w[0] <<= 1;
}
static void qb_div(qbig *q, const qbig *a, const qbig *d) {
  qbig r, qq;
  qb_zero(&r); qb_zero(&qq);
  for (int i = qb_len(a) * 64 - 1; i >= 0; i--) {
    qb_shl1(&r);
    r.w[0] |= (a->w[i / 64] >> (i % 64)) & 1;
    if (qb_cmp(&r, d) >= 0) { qb_sub(&r, &r, d); qq.w[i / 64] |= (qu64)1 << (i % 64); }
  }
  *q = qq;
}
static void qb_gcd(qbig *r, const qbig *x, const qbig *y) {
  qbig a = *x, b = *y;
  if (qb_len(&a) == 0) { *r = b; return; }
  if (qb_len(&b) == 0) { *r = a; return; }
  int sh = 0;
  while (((a.w[0] | b.w[0]) & 1) == 0) { qb_shr1(&a); qb_shr1(&b); sh++; }
  while ((a.w[0] & 1) == 0) qb_shr1(&a);
  for (;;) {
    while ((b.w[0] & 1) == 0) qb_shr1(&b);
    if (qb_cmp(&a, &b) > 0) { qbig t = a; a = b; b = t; }
    qb_sub(&b, &b, &a);
    if (qb_len(&b) == 0) break;
  }
  while (sh-- > 0) qb_shl1(&a);
  *r = a;
}

/* ---------------- Montgomery arithmetic ---------------- */
static void qm_mul(qbig *r, const qbig *a, const qbig *b, const qmctx *c) {
  qu64 t[QNL + 2];
  memset(t, 0, sizeof t);
  int k = c->k;
  const qu64 *n = c->n.w;
  for (int i = 0; i < k; i++) {
    qu64 cy = 0, bi = b->w[i];
    for (int j = 0; j < k; j++) {
      qu128 p = (qu128)a->w[j] * bi + t[j] + cy;
      t[j] = (qu64)p; cy = (qu64)(p >> 64);
    }
    qu128 s = (qu128)t[k] + cy;
    t[k] = (qu64)s; t[k + 1] = (qu64)(s >> 64);
    qu64 m = t[0] * c->ninv;
    qu128 p = (qu128)m * n[0] + t[0];
    cy = (qu64)(p >> 64);
    for (int j = 1; j < k; j++) {
      p = (qu128)m * n[j] + t[j] + cy;
      t[j - 1] = (qu64)p; cy = (qu64)(p >> 64);
    }
    s = (qu128)t[k] + cy;
    t[k - 1] = (qu64)s;
    t[k] = t[k + 1] + (qu64)(s >> 64);
  }
  bool ge = t[k] != 0;
  if (!ge) {
    ge = true;
    for (int i = k - 1; i >= 0; i--)
      if (t[i] != n[i]) { ge = t[i] > n[i]; break; }
  }
  if (ge) {
    qu64 br = 0;
    for (int i = 0; i < k; i++) {
      qu64 x = t[i], y = n[i];
      qu64 d = x - y; qu64 b1 = x < y;
      qu64 d2 = d - br; qu64 b2 = d < br;
      t[i] = d2; br = b1 | b2;
    }
  }
  qb_zero(r);
  for (int i = 0; i < k; i++) r->w[i] = t[i];
}
static void qm_add(qbig *r, const qbig *a, const qbig *b, const qmctx *c) {
  qb_add(r, a, b);
  if (qb_cmp(r, &c->n) >= 0) qb_sub(r, r, &c->n);
}
static void qm_sub(qbig *r, const qbig *a, const qbig *b, const qmctx *c) {
  if (qb_cmp(a, b) >= 0) qb_sub(r, a, b);
  else { qbig t; qb_add(&t, a, &c->n); qb_sub(r, &t, b); }
}
static void qm_init(qmctx *c, const qbig *n) {
  c->n = *n;
  c->k = qb_len(n);
  qu64 n0 = n->w[0], x = n0;
  for (int i = 0; i < 6; i++) x *= (qu64)2 - n0 * x;
  c->ninv = (qu64)0 - x;
  qbig t;
  qb_set(&t, 1);
  for (int i = 0; i < 128 * c->k; i++) qm_add(&t, &t, &t, c);
  c->r2 = t;
  qbig one;
  qb_set(&one, 1);
  qm_mul(&c->one, &one, &c->r2, c);
}
static void qm_from(qbig *r, qu64 v, const qmctx *c) {
  qbig b; qb_set(&b, v); qm_mul(r, &b, &c->r2, c);
}
static void qm_pow(qbig *r, const qbig *b, const qbig *e, const qmctx *c) {
  qbig res = c->one;
  for (int i = qb_len(e) * 64 - 1; i >= 0; i--) {
    qm_mul(&res, &res, &res, c);
    if ((e->w[i / 64] >> (i % 64)) & 1) qm_mul(&res, &res, b, c);
  }
  *r = res;
}

/* ---------------- primality / factoring ---------------- */
static bool qa_isprp(const qmctx *c) {
  static const unsigned bs[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
  qbig one1, nm1, d, zero, mone;
  qb_set(&one1, 1);
  qb_sub(&nm1, &c->n, &one1);
  d = nm1;
  int s = 0;
  while ((d.w[0] & 1) == 0) { qb_shr1(&d); s++; }
  qb_zero(&zero);
  qm_sub(&mone, &zero, &c->one, c);
  for (int i = 0; i < 12; i++) {
    qbig b, x;
    qm_from(&b, bs[i], c);
    qm_pow(&x, &b, &d, c);
    if (!qb_cmp(&x, &c->one) || !qb_cmp(&x, &mone)) continue;
    bool comp = true;
    for (int r = 1; r < s; r++) {
      qm_mul(&x, &x, &x, c);
      if (!qb_cmp(&x, &mone)) { comp = false; break; }
    }
    if (comp) return false;
  }
  return true;
}

static void qa_f(qbig *y, const qbig *C, const qmctx *c) {
  qm_mul(y, y, y, c);
  qm_add(y, y, C, c);
}

static bool qa_rho(qbig *f, const qmctx *c) {
  for (qu64 cc = 1; cc <= 3; cc++) {
    qbig C, y, x, ys, q, g, d;
    qm_from(&C, cc, c);
    qm_from(&y, 2, c);
    q = c->one;
    qb_set(&g, 1);
    x = y; ys = y;
    qu64 r = 1;
    while (qb_is1(&g) && r <= ((qu64)1 << 17)) {
      x = y;
      for (qu64 i = 0; i < r; i++) qa_f(&y, &C, c);
      qu64 k = 0;
      while (k < r && qb_is1(&g)) {
        ys = y;
        qu64 lim = r - k < 128 ? r - k : 128;
        for (qu64 i = 0; i < lim; i++) {
          qa_f(&y, &C, c);
          qm_sub(&d, &x, &y, c);
          qm_mul(&q, &q, &d, c);
        }
        qb_gcd(&g, &q, &c->n);
        k += lim;
      }
      r *= 2;
    }
    if (qb_is1(&g)) return false;
    if (!qb_cmp(&g, &c->n)) {
      do {
        qa_f(&ys, &C, c);
        qm_sub(&d, &x, &ys, c);
        qb_gcd(&g, &d, &c->n);
      } while (qb_is1(&g));
    }
    if (qb_cmp(&g, &c->n)) { *f = g; return true; }
  }
  return false;
}

/* Montgomery curve x-only arithmetic, (A+2)/4 = N/D */
static void qa_dbl(qpt *R, const qpt *P, const qbig *N, const qbig *D, const qmctx *c) {
  qbig s, d, t1, t2, t, t2D, u, X, Z;
  qm_add(&s, &P->X, &P->Z, c);
  qm_sub(&d, &P->X, &P->Z, c);
  qm_mul(&t1, &s, &s, c);
  qm_mul(&t2, &d, &d, c);
  qm_sub(&t, &t1, &t2, c);
  qm_mul(&t2D, &t2, D, c);
  qm_mul(&X, &t1, &t2D, c);
  qm_mul(&u, N, &t, c);
  qm_add(&u, &u, &t2D, c);
  qm_mul(&Z, &t, &u, c);
  R->X = X; R->Z = Z;
}
static void qa_add(qpt *R, const qpt *P, const qpt *Q, const qpt *Df, const qmctx *c) {
  qbig a, b, u, v, s, dd, X, Z;
  qm_sub(&a, &P->X, &P->Z, c);
  qm_add(&b, &Q->X, &Q->Z, c);
  qm_mul(&u, &a, &b, c);
  qm_add(&a, &P->X, &P->Z, c);
  qm_sub(&b, &Q->X, &Q->Z, c);
  qm_mul(&v, &a, &b, c);
  qm_add(&s, &u, &v, c);
  qm_mul(&s, &s, &s, c);
  qm_sub(&dd, &u, &v, c);
  qm_mul(&dd, &dd, &dd, c);
  qm_mul(&X, &Df->Z, &s, c);
  qm_mul(&Z, &Df->X, &dd, c);
  R->X = X; R->Z = Z;
}
static void qa_ladder(qpt *R, const qpt *P0, qu64 k, const qbig *N, const qbig *D, const qmctx *c) {
  qpt P = *P0, R0 = P, R1;
  if (k == 1) { *R = P; return; }
  qa_dbl(&R1, &P, N, D, c);
  int top = 63;
  while (!((k >> top) & 1)) top--;
  for (int i = top - 1; i >= 0; i--) {
    if ((k >> i) & 1) { qa_add(&R0, &R0, &R1, &P, c); qa_dbl(&R1, &R1, N, D, c); }
    else { qa_add(&R1, &R0, &R1, &P, c); qa_dbl(&R0, &R0, N, D, c); }
  }
  *R = R0;
}

#define QSV 250001
static unsigned char qa_comp[QSV];
static unsigned qa_pr[QSV / 2];
static int qa_np = 0;

#define QD 210
static qpt qa_bab[QD / 2 + 1];

static bool qa_ecm(qbig *f, const qmctx *c, qu64 sigma, qu64 B1, qu64 B2) {
  qbig U, V, t, w, N, D, g;
  qpt P;
  qm_from(&U, sigma * sigma - 5, c);
  qm_from(&V, 4 * sigma, c);
  qm_mul(&t, &U, &U, c); qm_mul(&P.X, &t, &U, c);
  qm_mul(&t, &V, &V, c); qm_mul(&P.Z, &t, &V, c);
  qm_sub(&w, &V, &U, c); qm_mul(&t, &w, &w, c); qm_mul(&t, &t, &w, c);
  qm_add(&w, &U, &U, c); qm_add(&w, &w, &U, c); qm_add(&w, &w, &V, c);
  qm_mul(&N, &t, &w, c);
  qm_mul(&D, &P.X, &V, c);
  for (int i = 0; i < 4; i++) qm_add(&D, &D, &D, c);

  for (int i = 0; i < qa_np && qa_pr[i] <= B1; i++) {
    qu64 p = qa_pr[i], q = p;
    while (q <= B1 / p) q *= p;
    qa_ladder(&P, &P, q, &N, &D, c);
  }
  qb_gcd(&g, &P.Z, &c->n);
  if (!qb_is1(&g)) {
    if (qb_cmp(&g, &c->n)) { *f = g; return true; }
    return false;
  }

  /* stage 2: baby-step giant-step, D = 210 */
  qpt Q2, DQ, R0, R1, Rn;
  qa_dbl(&Q2, &P, &N, &D, c);
  qa_bab[1] = P;
  qa_add(&qa_bab[3], &Q2, &P, &P, c);
  for (int j = 5; j < QD / 2; j += 2) qa_add(&qa_bab[j], &qa_bab[j - 2], &Q2, &qa_bab[j - 4], c);
  qa_ladder(&DQ, &P, QD, &N, &D, c);
  qu64 m0 = B1 / QD;
  if (m0 < 1) m0 = 1;
  qa_ladder(&R0, &P, m0 * QD, &N, &D, c);
  qa_ladder(&R1, &P, (m0 + 1) * QD, &N, &D, c);
  qbig acc = c->one, t1, t2;
  qu64 mmax = B2 / QD + 1;
  for (qu64 m = m0; m <= mmax; m++) {
    for (int j = 1; j < QD / 2; j += 2) {
      if (j % 3 == 0 || j % 5 == 0 || j % 7 == 0) continue;
      qm_mul(&t1, &R0.X, &qa_bab[j].Z, c);
      qm_mul(&t2, &qa_bab[j].X, &R0.Z, c);
      qm_sub(&t1, &t1, &t2, c);
      qm_mul(&acc, &acc, &t1, c);
    }
    qa_add(&Rn, &R1, &DQ, &R0, c);
    R0 = R1; R1 = Rn;
  }
  qb_gcd(&g, &acc, &c->n);
  if (!qb_is1(&g) && qb_cmp(&g, &c->n)) { *f = g; return true; }
  return false;
}

static void qa_split(qbig *f, const qmctx *c) {
  if (qa_rho(f, c)) return;
  qu64 sigma = 6;
  for (int cur = 0;; cur++) {
    qu64 B1 = cur < 20 ? 2000 : cur < 80 ? 11000 : cur < 300 ? 50000 : 250000;
    if (qa_ecm(f, c, sigma++, B1, 50 * B1)) return;
  }
}

/* m has no prime factor below 65536 */
static int qa_om(const qbig *m) {
  if (qb_len(m) == 0 || qb_is1(m)) return 0;
  if (qb_len(m) == 1 && m->w[0] < ((qu64)1 << 32)) return 1;
  qmctx c;
  qm_init(&c, m);
  if (qa_isprp(&c)) return 1;
  qbig f, q;
  qa_split(&f, &c);
  qb_div(&q, m, &f);
  return qa_om(&f) + qa_om(&q);
}

/* ---------------- A001372 in multiprecision ---------------- */
static qbig qa_T[QLIM], qa_Bt[QLIM], qa_S[QLIM], qa_M[QLIM], qa_Bb[QLIM], qa_A[QLIM];
static int qa_ready = 0;
static int qa_cache[QLIM];

static void qa_init(void) {
  if (qa_ready) return;
  for (qu64 i = 2; i < QSV; i++) {
    if (qa_comp[i]) continue;
    qa_pr[qa_np++] = (unsigned)i;
    for (qu64 j = i * i; j < QSV; j += i) qa_comp[j] = 1;
  }
  for (int i = 0; i < QLIM; i++) {
    qa_cache[i] = -1;
    if (i == 0) {
      qb_zero(&qa_T[0]); qb_zero(&qa_Bt[0]); qb_set(&qa_S[0], 1);
      qb_zero(&qa_M[0]); qb_zero(&qa_Bb[0]); qb_set(&qa_A[0], 1);
      continue;
    }
    qbig s, p, q;
    if (i == 1) qb_set(&qa_T[1], 1);
    else {
      qb_zero(&s);
      for (int k = 1; k < i; k++) { qb_mul(&p, &qa_Bt[k], &qa_T[i - k]); qb_add(&s, &s, &p); }
      qb_divsmall(&qa_T[i], &s, (qu64)(i - 1));
    }
    qb_zero(&s);
    for (int d = 1; d <= i; d++)
      if (i % d == 0) { qb_mulsmall(&p, &qa_T[d], (qu64)d); qb_add(&s, &s, &p); }
    qa_Bt[i] = s;
    qbig m;
    qb_zero(&s); qb_zero(&m);
    for (int j = 1; j <= i; j++) {
      qb_mul(&p, &qa_T[j], &qa_S[i - j]);
      qb_add(&s, &s, &p);
      qb_mulsmall(&q, &p, (qu64)j);
      qb_add(&m, &m, &q);
    }
    qa_S[i] = s; qa_M[i] = m;
    qb_zero(&s);
    for (int d = 1; d <= i; d++)
      if (i % d == 0) { qb_mulsmall(&p, &qa_M[d], (qu64)(i / d)); qb_add(&s, &s, &p); }
    qa_Bb[i] = s;
    qb_zero(&s);
    for (int k = 1; k <= i; k++) { qb_mul(&p, &qa_Bb[k], &qa_A[i - k]); qb_add(&s, &s, &p); }
    qb_divsmall(&qa_A[i], &s, (qu64)i);
  }
  qa_ready = 1;
}

seq_t a(idx_t n) {
  if (n >= QLIM) return 0;
  qa_init();
  if (qa_cache[n] >= 0) return (seq_t)qa_cache[n];
  qbig m = qa_A[n];
  int cnt = 0;
  if (!(qb_len(&m) == 0 || qb_is1(&m))) {
    for (int i = 0; i < qa_np && qa_pr[i] < 65536; i++) {
      qu64 p = qa_pr[i];
      for (;;) {
        qbig q;
        if (qb_divsmall(&q, &m, p) != 0) break;
        m = q;
        cnt++;
      }
      if (qb_len(&m) <= 1 && m.w[0] / p < p) break;
    }
    cnt += qa_om(&m);
  }
  qa_cache[n] = cnt;
  return (seq_t)cnt;
}
