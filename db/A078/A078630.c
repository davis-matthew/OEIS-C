/*
 * A078630  Numerators of coefficients of asymptotic expansion of probability
 *          p(n) (see A002816) in powers of 1/n.
 * https://oeis.org/A078630
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, frac
 * Formula:   p(n) = A002816(n)/((n-1)!/2) ~ exp(-2)*Sum_{k>=0} c(k)/n^k, a(n)
 *            = numerator(c(n)). Expanding the A002816 recurrence in 1/n gives
 *            a linear recurrence for the c(k): c(0) = 1, k*c(k) =
 *            Sum_{i=0..k-1} T(k,i)*c(i), where T(k,i) is a sum of terms
 *            r*binomial(q-1,q-i)*j^(q-i). Each r is a polynomial coe...
 * Range:     i8 n <= 4, i16 n <= 6, i32 n <= 10, i64 n <= 16, i128 n <= 25,
 *            big any n
 * Validated: full, pass, 51 terms through n = 50 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

typedef struct { int neg; size_t n; size_t cap; uint32_t *d; } A078630_bi;

static void A078630_init(A078630_bi *x) { x->neg = 0; x->n = 0; x->cap = 0; x->d = NULL; }
static void A078630_free(A078630_bi *x) { free(x->d); A078630_init(x); }
static void A078630_reserve(A078630_bi *x, size_t n) {
    if (n > x->cap) {
        size_t c = n + 8;
        x->d = (uint32_t *)realloc(x->d, c * sizeof(uint32_t));
        x->cap = c;
    }
}
static void A078630_trim(A078630_bi *x) {
    while (x->n && x->d[x->n - 1] == 0) x->n--;
    if (x->n == 0) x->neg = 0;
}
static void A078630_set_i64(A078630_bi *x, long long v) {
    unsigned long long u;
    x->neg = v < 0;
    u = v < 0 ? 0ULL - (unsigned long long)v : (unsigned long long)v;
    A078630_reserve(x, 2);
    x->d[0] = (uint32_t)u;
    x->d[1] = (uint32_t)(u >> 32);
    x->n = 2;
    A078630_trim(x);
}
static void A078630_copy(A078630_bi *dst, const A078630_bi *src) {
    A078630_reserve(dst, src->n);
    if (src->n) memcpy(dst->d, src->d, src->n * sizeof(uint32_t));
    dst->n = src->n;
    dst->neg = src->neg;
}
static void A078630_mul_small(A078630_bi *x, uint32_t m) {
    uint64_t carry = 0;
    size_t i;
    if (m == 0) { x->n = 0; x->neg = 0; return; }
    for (i = 0; i < x->n; i++) {
        uint64_t cur = (uint64_t)x->d[i] * m + carry;
        x->d[i] = (uint32_t)cur;
        carry = cur >> 32;
    }
    if (carry) {
        A078630_reserve(x, x->n + 1);
        x->d[x->n++] = (uint32_t)carry;
    }
}
static uint32_t A078630_div_small(A078630_bi *x, uint32_t m) {
    uint64_t rem = 0;
    size_t i = x->n;
    while (i-- > 0) {
        uint64_t cur = (rem << 32) | x->d[i];
        x->d[i] = (uint32_t)(cur / m);
        rem = cur % m;
    }
    A078630_trim(x);
    return (uint32_t)rem;
}
static uint32_t A078630_mod_small(const A078630_bi *x, uint32_t m) {
    uint64_t rem = 0;
    size_t i = x->n;
    while (i-- > 0) {
        uint64_t cur = (rem << 32) | x->d[i];
        rem = cur % m;
    }
    return (uint32_t)rem;
}
static void A078630_mul(A078630_bi *out, const A078630_bi *a, const A078630_bi *b) {
    size_t i, j, tot;
    if (a->n == 0 || b->n == 0) { out->n = 0; out->neg = 0; return; }
    tot = a->n + b->n;
    A078630_reserve(out, tot);
    for (i = 0; i < tot; i++) out->d[i] = 0;
    for (i = 0; i < a->n; i++) {
        uint64_t carry = 0;
        for (j = 0; j < b->n; j++) {
            uint64_t cur = (uint64_t)a->d[i] * b->d[j] + out->d[i + j] + carry;
            out->d[i + j] = (uint32_t)cur;
            carry = cur >> 32;
        }
        j = i + b->n;
        while (carry) {
            uint64_t cur = (uint64_t)out->d[j] + carry;
            out->d[j] = (uint32_t)cur;
            carry = cur >> 32;
            j++;
        }
    }
    out->n = tot;
    out->neg = a->neg ^ b->neg;
    A078630_trim(out);
}
static int A078630_cmpmag(const A078630_bi *a, const A078630_bi *b) {
    size_t i;
    if (a->n != b->n) return a->n > b->n ? 1 : -1;
    i = a->n;
    while (i-- > 0) {
        if (a->d[i] != b->d[i]) return a->d[i] > b->d[i] ? 1 : -1;
    }
    return 0;
}
static void A078630_add(A078630_bi *acc, const A078630_bi *b) {
    size_t i;
    if (b->n == 0) return;
    if (acc->n == 0) { A078630_copy(acc, b); return; }
    if (acc->neg == b->neg) {
        size_t m = acc->n > b->n ? acc->n : b->n;
        uint64_t carry = 0;
        A078630_reserve(acc, m + 1);
        for (i = 0; i < m; i++) {
            uint64_t av = i < acc->n ? acc->d[i] : 0;
            uint64_t bv = i < b->n ? b->d[i] : 0;
            uint64_t s = av + bv + carry;
            acc->d[i] = (uint32_t)s;
            carry = s >> 32;
        }
        acc->n = m;
        if (carry) acc->d[acc->n++] = (uint32_t)carry;
    } else {
        int c = A078630_cmpmag(acc, b);
        uint64_t borrow = 0;
        if (c == 0) { acc->n = 0; acc->neg = 0; return; }
        if (c > 0) {
            for (i = 0; i < acc->n; i++) {
                uint64_t bv = i < b->n ? b->d[i] : 0;
                uint64_t s = (uint64_t)acc->d[i] - bv - borrow;
                acc->d[i] = (uint32_t)s;
                borrow = (s >> 32) & 1;
            }
        } else {
            A078630_reserve(acc, b->n);
            for (i = 0; i < b->n; i++) {
                uint64_t av = i < acc->n ? acc->d[i] : 0;
                uint64_t s = (uint64_t)b->d[i] - av - borrow;
                acc->d[i] = (uint32_t)s;
                borrow = (s >> 32) & 1;
            }
            acc->n = b->n;
            acc->neg = b->neg;
        }
        A078630_trim(acc);
    }
}

static void A078630_pmul(long long *a, int da, const long long *b, int db) {
    long long t[16];
    int i, j;
    for (i = 0; i <= da + db; i++) t[i] = 0;
    for (i = 0; i <= da; i++)
        for (j = 0; j <= db; j++) t[i + j] += a[i] * b[j];
    for (i = 0; i <= da + db; i++) a[i] = t[i];
}

static long long A078630_R[6][8];
static bool A078630_ready = false;

static void A078630_setup(void) {
    long long lin[7][2];
    long long q1[3], q2[3], c3[4], t[16];
    int j, d, c, deg;
    for (c = 1; c <= 6; c++) { lin[c][0] = -(long long)c; lin[c][1] = 1; }
    q1[0] = 9; q1[1] = -7; q1[2] = 1;
    q2[0] = 3; q2[1] = -5; q2[2] = 1;
    c3[0] = -21; c3[1] = 18; c3[2] = -8; c3[3] = 1;
    for (j = 0; j < 6; j++) for (d = 0; d < 8; d++) A078630_R[j][d] = 0;

    for (d = 0; d < 3; d++) t[d] = q1[d];
    deg = 2;
    for (c = 1; c <= 5; c++) { A078630_pmul(t, deg, lin[c], 1); deg++; }
    for (d = 0; d <= deg; d++) A078630_R[0][d] = t[d];

    for (d = 0; d < 4; d++) t[d] = c3[d];
    deg = 3;
    for (c = 2; c <= 5; c++) { A078630_pmul(t, deg, lin[c], 1); deg++; }
    for (d = 0; d <= deg; d++) A078630_R[1][d] = -t[d];

    t[0] = 0; t[1] = 1;
    deg = 1;
    A078630_pmul(t, deg, lin[5], 1); deg++;
    A078630_pmul(t, deg, lin[3], 1); deg++;
    A078630_pmul(t, deg, lin[4], 1); deg++;
    A078630_pmul(t, deg, lin[5], 1); deg++;
    for (d = 0; d <= deg; d++) A078630_R[2][d] = -4 * t[d];

    t[0] = lin[6][0]; t[1] = 1;
    deg = 1;
    A078630_pmul(t, deg, q2, 2); deg += 2;
    A078630_pmul(t, deg, lin[4], 1); deg++;
    A078630_pmul(t, deg, lin[5], 1); deg++;
    for (d = 0; d <= deg; d++) A078630_R[3][d] = 2 * t[d];

    for (d = 0; d < 3; d++) t[d] = q1[d];
    deg = 2;
    A078630_pmul(t, deg, lin[5], 1); deg++;
    for (d = 0; d <= deg; d++) A078630_R[4][d] = -t[d];

    for (d = 0; d < 3; d++) t[d] = q2[d];
    deg = 2;
    A078630_pmul(t, deg, lin[5], 1); deg++;
    for (d = 0; d <= deg; d++) A078630_R[5][d] = -t[d];
    A078630_ready = true;
}

static A078630_bi *A078630_e = NULL;
static long long A078630_cap = 0;
static long long A078630_done = -1;

static void A078630_binom(A078630_bi *out, long long N, long long m) {
    long long t;
    A078630_set_i64(out, 1);
    if (m > N - m) m = N - m;
    for (t = 1; t <= m; t++) {
        A078630_mul_small(out, (uint32_t)(N - m + t));
        A078630_div_small(out, (uint32_t)t);
    }
}

static bool A078630_isprime(long long p) {
    long long q;
    if (p < 2) return false;
    for (q = 2; q * q <= p; q++) if (p % q == 0) return false;
    return true;
}

seq_t a(idx_t n) {
    long long N = (long long)n;
    long long k, i, p;
    A078630_bi x;
    seq_t res = 0;
    size_t li;

    if (!A078630_ready) A078630_setup();
    if (N + 1 > A078630_cap) {
        long long newcap = N + 64;
        A078630_e = (A078630_bi *)realloc(A078630_e, (size_t)newcap * sizeof(A078630_bi));
        for (i = A078630_cap; i < newcap; i++) A078630_init(&A078630_e[i]);
        A078630_cap = newcap;
    }
    if (A078630_done < 0) {
        A078630_set_i64(&A078630_e[0], 1);
        A078630_done = 0;
    }
    for (k = A078630_done + 1; k <= N; k++) {
        A078630_bi acc, t, term, tmp, prod;
        A078630_init(&acc); A078630_init(&t); A078630_init(&term);
        A078630_init(&tmp); A078630_init(&prod);
        for (i = 0; i < k; i++) {
            int j, d;
            if (A078630_e[i].n == 0) continue;
            t.n = 0; t.neg = 0;
            for (j = 0; j < 6; j++) {
                for (d = 0; d < 8; d++) {
                    long long q = (long long)d - 6 + k;
                    long long r = A078630_R[j][d];
                    if (r == 0 || q < 0) continue;
                    if (i == 0) {
                        if (q == 0) {
                            A078630_set_i64(&term, r);
                            A078630_add(&t, &term);
                        }
                    } else {
                        long long m = q - i, u;
                        if (m < 0) continue;
                        if (m > 0 && j == 0) continue;
                        A078630_binom(&term, q - 1, m);
                        for (u = 0; u < m; u++) A078630_mul_small(&term, (uint32_t)j);
                        if (r < 0) {
                            A078630_mul_small(&term, (uint32_t)(-r));
                            if (term.n) term.neg ^= 1;
                        } else {
                            A078630_mul_small(&term, (uint32_t)r);
                        }
                        A078630_add(&t, &term);
                    }
                }
            }
            if (t.n == 0) continue;
            A078630_copy(&tmp, &A078630_e[i]);
            {
                long long u;
                for (u = i + 1; u <= k - 1; u++) A078630_mul_small(&tmp, (uint32_t)u);
            }
            A078630_mul(&prod, &t, &tmp);
            A078630_add(&acc, &prod);
        }
        A078630_free(&A078630_e[k]);
        A078630_e[k] = acc;
        A078630_free(&t); A078630_free(&term); A078630_free(&tmp); A078630_free(&prod);
        A078630_done = k;
    }

    A078630_init(&x);
    A078630_copy(&x, &A078630_e[N]);
    if (x.n != 0) {
        for (p = 2; p <= N; p++) {
            long long v = 0, pp = p;
            if (!A078630_isprime(p)) continue;
            while (pp <= N) { v += N / pp; if (pp > N / p) break; pp *= p; }
            while (v > 0 && A078630_mod_small(&x, (uint32_t)p) == 0) {
                A078630_div_small(&x, (uint32_t)p);
                v--;
            }
        }
    }
    li = x.n;
    while (li-- > 0) {
        uint32_t hi = x.d[li] >> 16, lo = x.d[li] & 0xFFFFu;
        if (x.neg) {
            res = res * 65536 - (seq_t)(long long)hi;
            res = res * 65536 - (seq_t)(long long)lo;
        } else {
            res = res * 65536 + (seq_t)(long long)hi;
            res = res * 65536 + (seq_t)(long long)lo;
        }
    }
    A078630_free(&x);
    return res;
}
