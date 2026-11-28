/*
 * A323404  Lexicographically earliest sequence such that for all i, j, a(i) =
 *          a(j) => f(i) = f(j) where f(n) = [A003557(n), A023900(n),
 *          A063994(n)].
 * https://oeis.org/A323404
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = rank (by first occurrence) of the class of
 *            f(n)=[A003557(n),A023900(n),A063994(n)]; restricted-growth
 *            labelling computed by sieve + sort
 * Range:     u8 n <= 265, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>

typedef struct {
    uint64_t g, h, k;
    int s;
    uint64_t idx;
} A323404_rec;

static int A323404_cmp(const void *x, const void *y)
{
    const A323404_rec *p = (const A323404_rec *)x;
    const A323404_rec *q = (const A323404_rec *)y;
    if (p->g != q->g) return p->g < q->g ? -1 : 1;
    if (p->h != q->h) return p->h < q->h ? -1 : 1;
    if (p->s != q->s) return p->s < q->s ? -1 : 1;
    if (p->k != q->k) return p->k < q->k ? -1 : 1;
    if (p->idx != q->idx) return p->idx < q->idx ? -1 : 1;
    return 0;
}

static uint64_t A323404_gcd(uint64_t a, uint64_t b)
{
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

static uint64_t *A323404_cls = NULL;
static uint64_t A323404_lim = 0;

static void A323404_build(uint64_t L)
{
    A323404_rec *r = (A323404_rec *)malloc((L + 1) * sizeof(A323404_rec));
    uint64_t *cls = (uint64_t *)malloc((L + 1) * sizeof(uint64_t));
    uint64_t *rep = (uint64_t *)malloc((L + 1) * sizeof(uint64_t));
    uint64_t m;
    for (m = 1; m <= L; m++) {
        uint64_t t = m, g = 1, h = 1, k = 1;
        int s = 0;
        uint64_t p;
        for (p = 2; p * p <= t; p++) {
            if (t % p == 0) {
                uint64_t e = 0;
                while (t % p == 0) { t /= p; e++; }
                for (uint64_t i = 1; i < e; i++) g *= p;
                h *= (p - 1);
                s ^= 1;
                k *= A323404_gcd(p - 1, m - 1);
            }
        }
        if (t > 1) {
            h *= (t - 1);
            s ^= 1;
            k *= A323404_gcd(t - 1, m - 1);
        }
        r[m - 1].g = g; r[m - 1].h = h; r[m - 1].s = s; r[m - 1].k = k; r[m - 1].idx = m;
    }
    qsort(r, L, sizeof(A323404_rec), A323404_cmp);
    {
        uint64_t i;
        for (i = 0; i < L; i++) {
            if (i > 0 && r[i].g == r[i-1].g && r[i].h == r[i-1].h &&
                r[i].s == r[i-1].s && r[i].k == r[i-1].k)
                rep[r[i].idx] = rep[r[i-1].idx];
            else
                rep[r[i].idx] = r[i].idx;
        }
    }
    {
        uint64_t cnt = 0;
        for (m = 1; m <= L; m++) {
            if (rep[m] == m) { cnt++; cls[m] = cnt; }
            else cls[m] = cls[rep[m]];
        }
    }
    free(r);
    free(rep);
    if (A323404_cls) free(A323404_cls);
    A323404_cls = cls;
    A323404_lim = L;
}

seq_t a(idx_t n)
{
    if (n > A323404_lim) {
        uint64_t L = A323404_lim * 2;
        if (L < 1024) L = 1024;
        if (L < (uint64_t)n) L = (uint64_t)n;
        A323404_build(L);
    }
    return (seq_t)A323404_cls[n];
}
