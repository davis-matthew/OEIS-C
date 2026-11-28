/*
 * A324531  Lexicographically earliest sequence such that for all i, j >= 1,
 *          a(i) = a(j) => f(i) = f(j), where f(n) = [A278222(n), A318458(n)]
 *          for all other numbers, except f(1) = 0.
 * https://oeis.org/A324531
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = rank by first appearance of f(n) = [A278222(n),
 *            A318458(n)] (f(1)=0); computed by sieve + sort
 * Range:     u8 n <= 413, u16 n <= 34075, u32 n <= 34078, u64 n <= 34016,
 *            u128 n <= 34174, big n <= 34153
 * Validated: full, timeout, 34153 terms through n = 34153 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

typedef struct { uint64_t k1; uint64_t k2; uint64_t idx; } A324531_rec;

static int A324531_cmp(const void *x, const void *y)
{
    const A324531_rec *p = (const A324531_rec *)x;
    const A324531_rec *q = (const A324531_rec *)y;
    if (p->k1 != q->k1) return p->k1 < q->k1 ? -1 : 1;
    if (p->k2 != q->k2) return p->k2 < q->k2 ? -1 : 1;
    if (p->idx != q->idx) return p->idx < q->idx ? -1 : 1;
    return 0;
}

static const unsigned A324531_pr[64] = {
    2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,
    73,79,83,89,97,101,103,107,109,113,127,131,137,139,149,151,157,163,167,173,
    179,181,191,193,197,199,211,223,227,229,233,239,241,251,257,263,269,271,277,281,
    283,293,307,311
};

static uint64_t A324531_A278222(uint64_t n)
{
    int e[72];
    int v[72];
    int i, j, k, cnt = 0;
    for (i = 0; i < 72; i++) e[i] = 0;
    uint64_t m = n;
    int idx = 0;
    while (m > 0) {
        if (m & 1) { e[idx]++; m = (m - 1) / 2; }
        else { m /= 2; idx++; }
    }
    for (i = 0; i < 72; i++) if (e[i] > 0) v[cnt++] = e[i];
    for (i = 1; i < cnt; i++) {
        int x = v[i];
        j = i - 1;
        while (j >= 0 && v[j] < x) { v[j + 1] = v[j]; j--; }
        v[j + 1] = x;
    }
    uint64_t result = 1;
    for (i = 0; i < cnt && i < 64; i++)
        for (k = 0; k < v[i]; k++) result *= (uint64_t)A324531_pr[i];
    return result;
}

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    size_t d, k, m;
    if (N < 1) return 0;
    uint64_t *prop = (uint64_t *)calloc(N + 1, sizeof(uint64_t));
    A324531_rec *arr = (A324531_rec *)malloc(N * sizeof(A324531_rec));
    unsigned char *isfirst = (unsigned char *)calloc(N + 1, 1);
    uint64_t *K1 = (uint64_t *)malloc((N + 1) * sizeof(uint64_t));
    uint64_t *K2 = (uint64_t *)malloc((N + 1) * sizeof(uint64_t));
    for (d = 1; d <= N / 2; ++d)
        for (k = 2 * d; k <= N; k += d) prop[k] += d;
    for (m = 1; m <= N; ++m) {
        uint64_t k1, k2;
        if (m == 1) { k1 = 0; k2 = 0; }
        else {
            k1 = A324531_A278222((uint64_t)m);
            k2 = (uint64_t)m & prop[m];
        }
        K1[m] = k1; K2[m] = k2;
        arr[m - 1].k1 = k1;
        arr[m - 1].k2 = k2;
        arr[m - 1].idx = m;
    }
    qsort(arr, N, sizeof(A324531_rec), A324531_cmp);
    for (m = 0; m < N; ++m)
        if (m == 0 || arr[m].k1 != arr[m - 1].k1 || arr[m].k2 != arr[m - 1].k2)
            isfirst[arr[m].idx] = 1;
    uint64_t fi = 0;
    for (m = 0; m < N; ++m)
        if (arr[m].k1 == K1[N] && arr[m].k2 == K2[N]) { fi = arr[m].idx; break; }
    uint64_t rank = 0;
    for (m = 1; m <= (size_t)fi; ++m) rank += isfirst[m];
    free(prop); free(arr); free(isfirst); free(K1); free(K2);
    return (seq_t)rank;
}
