/*
 * A095398  Number of steps required to reach 1 for iterated modified juggler
 *          map of A095396.
 * https://oeis.org/A095398
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of steps of the map x -> floor(x^(2/3)) (x even),
 *            x -> floor(x^(3/2)) (x odd), from x = n until x = 1 (A095396
 *            iterated); exact bignum simulation
 * Range:     u8 n <= 81, u16 n <= 81, u32 n <= 81, u64 n <= 81, u128 n <= 81,
 *            big any n
 * Validated: partial, pass, 81 terms through n = 81 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <string.h>

#define JM_L 96

typedef struct { uint32_t d[JM_L]; int n; } jmbig;

static void jm_trim(jmbig *a) {
    while (a->n > 0 && a->d[a->n - 1] == 0) a->n--;
}

static void jm_mul(jmbig *r, const jmbig *a, const jmbig *b) {
    jmbig t;
    memset(&t, 0, sizeof(t));
    for (int i = 0; i < a->n; i++) {
        uint64_t c = 0;
        for (int j = 0; j < b->n && i + j < JM_L; j++) {
            uint64_t v = (uint64_t)a->d[i] * b->d[j] + t.d[i + j] + c;
            t.d[i + j] = (uint32_t)v;
            c = v >> 32;
        }
        if (i + b->n < JM_L) t.d[i + b->n] = (uint32_t)c;
    }
    t.n = JM_L;
    jm_trim(&t);
    *r = t;
}

static int jm_cmp(const jmbig *a, const jmbig *b) {
    if (a->n != b->n) return a->n < b->n ? -1 : 1;
    for (int i = a->n; i-- > 0;) {
        if (a->d[i] != b->d[i]) return a->d[i] < b->d[i] ? -1 : 1;
    }
    return 0;
}

static int jm_bits(const jmbig *a) {
    if (a->n == 0) return 0;
    uint32_t t = a->d[a->n - 1];
    int b = 0;
    while (t) { b++; t >>= 1; }
    return 32 * (a->n - 1) + b;
}

/* floor of k-th root (k = 2 or 3) of N by bitwise search */
static void jm_root(jmbig *r, const jmbig *N, int k) {
    jmbig res;
    memset(&res, 0, sizeof(res));
    int rb = (jm_bits(N) + k - 1) / k;
    for (int i = rb - 1; i >= 0; i--) {
        if (i / 32 + 1 > res.n) res.n = i / 32 + 1;
        res.d[i / 32] |= (uint32_t)1 << (i % 32);
        jmbig p;
        jm_mul(&p, &res, &res);
        if (k == 3) jm_mul(&p, &p, &res);
        if (jm_cmp(&p, N) > 0) {
            res.d[i / 32] &= ~((uint32_t)1 << (i % 32));
            jm_trim(&res);
        }
    }
    *r = res;
}

seq_t a(idx_t n) {
    jmbig x;
    memset(&x, 0, sizeof(x));
    x.d[0] = (uint32_t)n;
    x.d[1] = (uint32_t)((uint64_t)n >> 32);
    x.n = 2;
    jm_trim(&x);
    seq_t steps = 0;
    while (!(x.n == 1 && x.d[0] == 1)) {
        jmbig N, nx;
        jm_mul(&N, &x, &x);
        if ((x.d[0] & 1) == 0) {
            jm_root(&nx, &N, 3);
        } else {
            jm_mul(&N, &N, &x);
            jm_root(&nx, &N, 2);
        }
        x = nx;
        steps++;
    }
    return steps;
}
