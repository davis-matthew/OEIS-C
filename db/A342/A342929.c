/*
 * A342929  Number of divisors of A025487(n), counting divisor multiplicity in
 *          A025487(n).
 * https://oeis.org/A342929
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A169594(A025487(n)); A025487(n) = prod prime(i)^e_i with
 *            e_1>=e_2>=...; found by enumerating exponent signatures in order
 *            of size, then A169594 = 1 + sum_{m>=1} (prod_i (floor(e_i/m)+1)
 *            - 1)
 * Range:     u8 n <= 293, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <math.h>

#define A342929_NP 40

typedef struct {
    double lg;
    unsigned short e[A342929_NP];
} A342929_rec;

static const int A342929_primes[A342929_NP] = {
    2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,
    73,79,83,89,97,101,103,107,109,113,127,131,137,139,149,151,157,163,167,173
};

static A342929_rec *A342929_buf;
static size_t A342929_cnt, A342929_cap;
static double A342929_L;
static double A342929_lp[A342929_NP];
static unsigned short A342929_cur[A342929_NP];

static void A342929_record(double lg)
{
    if (A342929_cnt == A342929_cap) {
        A342929_cap = A342929_cap ? A342929_cap * 2 : 1024;
        A342929_buf = (A342929_rec *)realloc(A342929_buf, A342929_cap * sizeof(A342929_rec));
    }
    A342929_buf[A342929_cnt].lg = lg;
    for (int i = 0; i < A342929_NP; ++i) A342929_buf[A342929_cnt].e[i] = A342929_cur[i];
    ++A342929_cnt;
}

static void A342929_dfs(int k, unsigned short maxe, double lg)
{
    if (k >= A342929_NP) return;
    double v = lg;
    for (unsigned short e = 1; e <= maxe; ++e) {
        v += A342929_lp[k];
        if (v > A342929_L) break;
        A342929_cur[k] = e;
        A342929_record(v);
        A342929_dfs(k + 1, e, v);
    }
    A342929_cur[k] = 0;
}

static int A342929_cmp(const void *a, const void *b)
{
    double x = ((const A342929_rec *)a)->lg, y = ((const A342929_rec *)b)->lg;
    return (x > y) - (x < y);
}

seq_t a(idx_t n)
{
    for (int i = 0; i < A342929_NP; ++i) A342929_lp[i] = log((double)A342929_primes[i]);

    A342929_L = 30.0;
    A342929_rec *sel = NULL;
    unsigned short ex[A342929_NP];
    for (;;) {
        A342929_cnt = 0;
        for (int i = 0; i < A342929_NP; ++i) A342929_cur[i] = 0;
        A342929_record(0.0);
        A342929_dfs(0, 60000, 0.0);
        if ((idx_t)A342929_cnt >= n) break;
        A342929_L *= 1.5;
    }
    qsort(A342929_buf, A342929_cnt, sizeof(A342929_rec), A342929_cmp);
    sel = &A342929_buf[(size_t)(n - 1)];
    unsigned maxe = 0;
    for (int i = 0; i < A342929_NP; ++i) {
        ex[i] = sel->e[i];
        if (ex[i] > maxe) maxe = ex[i];
    }
    free(A342929_buf);
    A342929_buf = NULL;
    A342929_cnt = A342929_cap = 0;

    seq_t total = 1;
    for (unsigned m = 1; m <= maxe; ++m) {
        seq_t prod = 1;
        for (int i = 0; i < A342929_NP; ++i) {
            if (ex[i] == 0) break;
            prod *= (seq_t)(ex[i] / m + 1);
        }
        total += prod - 1;
    }
    return total;
}
