/*
 * A336460  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => f(i) = f(j), where f(n) = [A278222(n), A336158(n), A336466(n)],
 *          for all i, j >= 1.
 * https://oeis.org/A336460
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of [A278222(n),
 *            A336158(n), A336466(n)]; computed by sieve + sorting of the
 *            triples
 * Range:     u8 n <= 554, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct { uint64_t x, y, z; uint32_t idx; } A336460_rec;

static const unsigned A336460_pr[64] = {
    2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,
    73,79,83,89,97,101,103,107,109,113,127,131,137,139,149,151,157,163,167,173,
    179,181,191,193,197,199,211,223,227,229,233,239,241,251,257,263,269,271,277,281,
    283,293,307,311
};

static uint32_t *A336460_ids = NULL;
static uint64_t A336460_M = 0;

static int A336460_cmp(const void *pa, const void *pb)
{
    const A336460_rec *a = (const A336460_rec *)pa;
    const A336460_rec *b = (const A336460_rec *)pb;
    if (a->x != b->x) return a->x < b->x ? -1 : 1;
    if (a->y != b->y) return a->y < b->y ? -1 : 1;
    if (a->z != b->z) return a->z < b->z ? -1 : 1;
    if (a->idx != b->idx) return a->idx < b->idx ? -1 : 1;
    return 0;
}

static uint64_t A336460_sig(int *v, int cnt)
{
    int i, j, k;
    for (i = 1; i < cnt; i++) {
        int x = v[i];
        j = i - 1;
        while (j >= 0 && v[j] < x) { v[j + 1] = v[j]; j--; }
        v[j + 1] = x;
    }
    uint64_t r = 1;
    for (i = 0; i < cnt && i < 64; i++)
        for (k = 0; k < v[i]; k++) r *= A336460_pr[i];
    return r;
}

static uint64_t A336460_f1(uint64_t n)
{
    int e[72], v[72];
    int i, cnt = 0, idx = 0;
    for (i = 0; i < 72; i++) e[i] = 0;
    uint64_t m = n;
    while (m > 0) {
        if (m & 1) { e[idx]++; m = (m - 1) / 2; }
        else { m /= 2; idx++; }
    }
    for (i = 0; i < 72; i++) if (e[i] > 0) v[cnt++] = e[i];
    return A336460_sig(v, cnt);
}

static void A336460_build(uint64_t M)
{
    uint32_t *spf = (uint32_t *)calloc(M + 1, sizeof(uint32_t));
    A336460_rec *r = (A336460_rec *)malloc(M * sizeof(A336460_rec));
    uint32_t *rep = (uint32_t *)malloc((M + 1) * sizeof(uint32_t));
    uint64_t i, j;
    for (i = 2; i <= M; i++) {
        if (spf[i] == 0) {
            for (j = i; j <= M; j += i) if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
    }
    for (i = 1; i <= M; i++) {
        uint64_t m = i;
        uint64_t f3 = 1;
        int v[72];
        int cnt = 0;
        while (m > 1) {
            uint32_t p = spf[m];
            int ex = 0;
            while (m % p == 0) { m /= p; ex++; }
            uint64_t od = p - 1;
            while ((od & 1) == 0) od >>= 1;
            while (ex-- > 0) f3 *= od;
            (void)cnt; (void)v;
        }
        /* odd part signature */
        uint64_t o = i;
        while ((o & 1) == 0) o >>= 1;
        cnt = 0;
        while (o > 1) {
            uint32_t p = spf[o];
            int ex = 0;
            while (o % p == 0) { o /= p; ex++; }
            v[cnt++] = ex;
        }
        r[i - 1].x = A336460_f1(i);
        r[i - 1].y = A336460_sig(v, cnt);
        r[i - 1].z = f3;
        r[i - 1].idx = (uint32_t)i;
    }
    qsort(r, M, sizeof(A336460_rec), A336460_cmp);
    for (i = 0; i < M; i++) {
        if (i > 0 && r[i].x == r[i-1].x && r[i].y == r[i-1].y && r[i].z == r[i-1].z)
            rep[r[i].idx] = rep[r[i-1].idx];
        else
            rep[r[i].idx] = r[i].idx;
    }
    free(A336460_ids);
    A336460_ids = (uint32_t *)malloc((M + 1) * sizeof(uint32_t));
    uint32_t c = 0;
    for (i = 1; i <= M; i++) {
        if (rep[i] == i) A336460_ids[i] = ++c;
        else A336460_ids[i] = A336460_ids[rep[i]];
    }
    A336460_M = M;
    free(spf); free(r); free(rep);
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if ((uint64_t)n > A336460_M) {
        uint64_t M = A336460_M * 2;
        if (M < 1024) M = 1024;
        if (M < (uint64_t)n) M = (uint64_t)n;
        A336460_build(M);
    }
    return (seq_t)A336460_ids[n];
}
