/*
 * A324538  Lexicographically earliest sequence such that a(i) = a(j) => f(i)
 *          = f(j), where f(n) = A324537(n) for all other numbers, except f(1)
 *          = 0.
 * https://oeis.org/A324538
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = rank of first occurrence of f(n) among f(1..n), with
 *            f(1)=0 and f(n)=A324537(n) otherwise (restricted growth
 *            sequence; computed via a sieve and hashed multiset signatures)
 * Range:     u8 n <= 647, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdbool.h>

typedef struct { uint64_t h; uint64_t idx; } A324538_pair;

static uint64_t *A324538_tab = 0;
static size_t A324538_tabN = 0;

static int A324538_cmpu(const void *a, const void *b) {
    uint64_t x = *(const uint64_t *)a, y = *(const uint64_t *)b;
    return (x > y) - (x < y);
}

static int A324538_cmpp(const void *a, const void *b) {
    const A324538_pair *x = (const A324538_pair *)a, *y = (const A324538_pair *)b;
    if (x->h != y->h) return x->h < y->h ? -1 : 1;
    return (x->idx > y->idx) - (x->idx < y->idx);
}

static void A324538_build(size_t N) {
    uint32_t *spf = (uint32_t *)calloc(N + 1, sizeof(uint32_t));
    uint32_t *pi = (uint32_t *)calloc(N + 1, sizeof(uint32_t));
    uint64_t *v = (uint64_t *)calloc(N + 1, sizeof(uint64_t));
    for (size_t i = 2; i <= N; i++) {
        if (spf[i] == 0) {
            for (size_t j = i; j <= N; j += i)
                if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
    }
    for (size_t i = 1; i <= N; i++)
        pi[i] = pi[i - 1] + ((i >= 2 && spf[i] == i) ? 1 : 0);
    for (size_t d = 3; d <= N; d++) {
        size_t t = d;
        uint64_t Om = 0, om = 0, lpf = 1;
        while (t > 1) {
            uint32_t p = spf[t];
            om++;
            lpf = p;
            while (t % p == 0) { t /= p; Om++; }
        }
        v[d] = (Om - om) + pi[lpf] - 1;
    }
    size_t cap = 2;
    while (cap * cap <= N) cap++;
    cap = 2 * cap + 8;
    uint64_t *vals = (uint64_t *)malloc(cap * sizeof(uint64_t));
    A324538_pair *pr = (A324538_pair *)malloc((N + 1) * sizeof(A324538_pair));
    for (size_t k = 1; k <= N; k++) {
        uint64_t h = 0xcbf29ce484222325ULL;
        if (k == 1) {
            h = 0x1234567890abcdefULL;
        } else {
            size_t cnt = 0;
            for (size_t i = 1; i * i <= k; i++) {
                if (k % i != 0) continue;
                if (i > 2) vals[cnt++] = v[i];
                size_t o = k / i;
                if (o != i && o > 2) vals[cnt++] = v[o];
            }
            qsort(vals, cnt, sizeof(uint64_t), A324538_cmpu);
            size_t i = 0;
            while (i < cnt) {
                size_t j = i;
                while (j < cnt && vals[j] == vals[i]) j++;
                if (j - i > 1) {
                    h = (h ^ (vals[i] + 0x9e3779b97f4a7c15ULL)) * 0x100000001b3ULL;
                    h ^= h >> 29;
                    h = (h ^ (uint64_t)(j - i)) * 0xff51afd7ed558ccdULL;
                    h ^= h >> 32;
                }
                i = j;
            }
        }
        pr[k].h = h;
        pr[k].idx = k;
    }
    qsort(pr + 1, N, sizeof(A324538_pair), A324538_cmpp);
    uint64_t *gmin = (uint64_t *)malloc((N + 1) * sizeof(uint64_t));
    size_t i = 1;
    while (i <= N) {
        size_t j = i;
        while (j <= N && pr[j].h == pr[i].h) {
            gmin[pr[j].idx] = pr[i].idx;
            j++;
        }
        i = j;
    }
    uint64_t *res = (uint64_t *)malloc((N + 1) * sizeof(uint64_t));
    uint64_t c = 0;
    for (size_t k = 1; k <= N; k++) {
        if (gmin[k] == k) { c++; res[k] = c; }
        else res[k] = res[gmin[k]];
    }
    free(A324538_tab);
    A324538_tab = res;
    A324538_tabN = N;
    free(spf); free(pi); free(v); free(vals); free(pr); free(gmin);
}

seq_t a(idx_t n) {
    size_t N = (size_t)n;
    if (N > A324538_tabN) {
        size_t M = A324538_tabN * 2;
        if (M < N) M = N;
        if (M < 1024) M = 1024;
        A324538_build(M);
    }
    return (seq_t)A324538_tab[N];
}
