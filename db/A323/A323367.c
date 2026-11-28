/*
 * A323367  Lexicographically earliest such sequence a that for all i, j, a(i)
 *          = a(j) => f(i) = f(j), where f(n) = 0 for odd primes, and f(n) =
 *          A323366(n) for any other number.
 * https://oeis.org/A323367
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth transform of f, where f(k)=0 for odd
 *            primes k and f(k)=[k mod 2, A003557(k), A173557(k)] otherwise;
 *            computed by sorting the keys of 1..n
 * Range:     u8 n <= 385, u16 n <= 32290, u32 n <= 32035, u64 n <= 32091,
 *            u128 n <= 32163, big n <= 32589
 * Validated: full, timeout, 32589 terms through n = 32589 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

typedef struct {
    uint64_t b, c, idx;
    unsigned par;
} A323367_rec;

static int A323367_keycmp(const A323367_rec *p, const A323367_rec *q)
{
    if (p->par != q->par) return p->par < q->par ? -1 : 1;
    if (p->b != q->b) return p->b < q->b ? -1 : 1;
    if (p->c != q->c) return p->c < q->c ? -1 : 1;
    return 0;
}

static int A323367_cmp(const void *x, const void *y)
{
    const A323367_rec *p = (const A323367_rec *)x;
    const A323367_rec *q = (const A323367_rec *)y;
    int k = A323367_keycmp(p, q);
    if (k) return k;
    if (p->idx != q->idx) return p->idx < q->idx ? -1 : 1;
    return 0;
}

static void A323367_key(uint64_t n, A323367_rec *r)
{
    uint64_t b = 1, c = 1, m = n;
    int nd = 0, maxe = 0;
    for (uint64_t p = 2; p <= m / p; ++p) {
        if (m % p == 0) {
            int e = 0;
            while (m % p == 0) { m /= p; e++; }
            c *= (p - 1);
            for (int i = 1; i < e; i++) b *= p;
            nd++;
            if (e > maxe) maxe = e;
        }
    }
    if (m > 1) { c *= (m - 1); nd++; if (maxe < 1) maxe = 1; }
    r->idx = n;
    if ((n & 1u) && n > 1 && nd == 1 && maxe == 1) {
        r->par = 2; r->b = 0; r->c = 0;   /* odd prime class */
    } else {
        r->b = b; r->c = c; r->par = (unsigned)(n & 1u);
    }
}

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    A323367_rec *v = (A323367_rec *)malloc(N * sizeof(A323367_rec));
    unsigned char *first = (unsigned char *)calloc(N + 1, 1);
    size_t i;
    uint64_t f = (uint64_t)n;
    for (i = 0; i < N; i++) A323367_key((uint64_t)(i + 1), &v[i]);
    qsort(v, N, sizeof(A323367_rec), A323367_cmp);
    size_t gstart = 0;
    for (i = 0; i < N; i++) {
        if (i == 0 || A323367_keycmp(&v[i], &v[i - 1]) != 0) {
            gstart = i;
            first[v[i].idx] = 1;
        }
        if (v[i].idx == (uint64_t)n) f = v[gstart].idx;
    }
    uint64_t cnt = 0;
    for (uint64_t m = 1; m <= f; m++) cnt += first[m];
    free(v);
    free(first);
    return (seq_t)cnt;
}
