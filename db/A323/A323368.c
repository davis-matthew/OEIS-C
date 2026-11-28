/*
 * A323368  Lexicographically earliest sequence such that a(i) = a(j) =>
 *          A000035(i) = A000035(j) and A003557(i) = A003557(j) and A048250(i)
 *          = A048250(j), for all i, j.
 * https://oeis.org/A323368
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = rank by first occurrence of the class of n, where i ~ j
 *            iff A000035(i)=A000035(j), A003557(i)=A003557(j),
 *            A048250(i)=A048250(j); computed by direct enumeration of 1..n
 *            with a sort
 * Range:     u8 n <= 324, u16 n <= 32415, u32 n <= 32122, u64 n <= 32058,
 *            u128 n <= 32317, big n <= 32344
 * Validated: full, timeout, 32344 terms through n = 32344 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

typedef struct {
    uint64_t p, s, idx;
    unsigned par;
} A323368_rec;

static int A323368_cmp(const void *x, const void *y)
{
    const A323368_rec *a = (const A323368_rec *)x;
    const A323368_rec *b = (const A323368_rec *)y;
    if (a->par != b->par) return a->par < b->par ? -1 : 1;
    if (a->p != b->p) return a->p < b->p ? -1 : 1;
    if (a->s != b->s) return a->s < b->s ? -1 : 1;
    if (a->idx != b->idx) return a->idx < b->idx ? -1 : 1;
    return 0;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if (N <= 1) return (seq_t)1;
    A323368_rec *r = (A323368_rec *)malloc(sizeof(A323368_rec) * (size_t)N);
    unsigned char *first = (unsigned char *)calloc((size_t)N + 1, 1);
    if (!r || !first) { free(r); free(first); return (seq_t)0; }

    for (uint64_t m = 1; m <= N; m++) {
        uint64_t t = m, rad = 1, sg = 1;
        for (uint64_t p = 2; p <= t / p; p++) {
            if (t % p == 0) {
                rad *= p;
                sg *= (p + 1);
                while (t % p == 0) t /= p;
            }
        }
        if (t > 1) { rad *= t; sg *= (t + 1); }
        r[m - 1].par = (unsigned)(m & 1u);
        r[m - 1].p = m / rad;
        r[m - 1].s = sg;
        r[m - 1].idx = m;
    }
    A323368_rec target = r[N - 1];
    qsort(r, (size_t)N, sizeof(A323368_rec), A323368_cmp);

    uint64_t f = N;
    for (uint64_t i = 0; i < N; i++) {
        if (i == 0 || r[i].par != r[i - 1].par || r[i].p != r[i - 1].p ||
            r[i].s != r[i - 1].s) {
            first[r[i].idx] = 1;
            if (r[i].par == target.par && r[i].p == target.p && r[i].s == target.s)
                f = r[i].idx;
        }
    }
    uint64_t cnt = 0;
    for (uint64_t m = 1; m <= f; m++) cnt += first[m];
    free(r);
    free(first);
    return (seq_t)cnt;
}
