/*
 * A336162  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A278222(i) = A278222(j) and A335915(i) = A335915(j), for all i,
 *          j >= 1.
 * https://oeis.org/A336162
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of the pairs
 *            [A278222(n), A335915(n)]; computed by sorting pairs for indices
 *            1..n and ranking first occurrences
 * Range:     u8 n <= 390, u16 n <= 9132, u32 n <= 29762, u64 n <= 29479,
 *            u128 n <= 28755, big n <= 20531
 * Validated: full, timeout, 20531 terms through n = 20531 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

static const unsigned A278222_pr[64] = {
    2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,
    73,79,83,89,97,101,103,107,109,113,127,131,137,139,149,151,157,163,167,173,
    179,181,191,193,197,199,211,223,227,229,233,239,241,251,257,263,269,271,277,281,
    283,293,307,311
};

static seq_t A278222_a(idx_t n)
{
    int e[72];
    int i, j, k, cnt = 0;
    for (i = 0; i < 72; i++) e[i] = 0;
    idx_t m = n;
    int idx = 0;
    while (m > 0) {
        if (m & 1) {
            e[idx]++;
            m = (m - 1) / 2;
        } else {
            m /= 2;
            idx++;
        }
    }
    int v[72];
    for (i = 0; i < 72; i++) if (e[i] > 0) v[cnt++] = e[i];
    for (i = 1; i < cnt; i++) {
        int x = v[i];
        j = i - 1;
        while (j >= 0 && v[j] < x) { v[j + 1] = v[j]; j--; }
        v[j + 1] = x;
    }
    seq_t result = 1;
    for (i = 0; i < cnt && i < 64; i++) {
        for (k = 0; k < v[i]; k++) result *= (seq_t)A278222_pr[i];
    }
    return result;
}

static idx_t A335915_odd(idx_t x)
{
    if (x == 0)
        return 0;
    while ((x & 1) == 0)
        x >>= 1;
    return x;
}

static seq_t A335915_fp(idx_t p)
{
    if (p == 2)
        return (seq_t)1;
    return (seq_t)A335915_odd(p - 1) * (seq_t)A335915_odd(p + 1);
}

static seq_t A335915_a(idx_t n)
{
    seq_t result = (seq_t)1;
    idx_t m = n;
    if (m <= 1)
        return result;
    for (idx_t p = 2; p <= m / p; ++p) {
        if (m % p == 0) {
            seq_t f = A335915_fp(p);
            while (m % p == 0) {
                m /= p;
                result *= f;
            }
        }
    }
    if (m > 1)
        result *= A335915_fp(m);
    return result;
}

static seq_t *A336162_P1;
static seq_t *A336162_P2;

static int A336162_cmp(const void *x, const void *y)
{
    idx_t i = *(const idx_t *)x, j = *(const idx_t *)y;
    if (A336162_P1[i] < A336162_P1[j]) return -1;
    if (A336162_P1[j] < A336162_P1[i]) return 1;
    if (A336162_P2[i] < A336162_P2[j]) return -1;
    if (A336162_P2[j] < A336162_P2[i]) return 1;
    if (i < j) return -1;
    if (i > j) return 1;
    return 0;
}

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    A336162_P1 = mem_new(seq_t, N + 1);
    A336162_P2 = mem_new(seq_t, N + 1);
    idx_t *ord = (idx_t *)malloc(N * sizeof(idx_t));
    unsigned char *isfirst = (unsigned char *)calloc(N + 1, 1);
    size_t m;
    for (m = 1; m <= N; m++) {
        A336162_P1[m] = A278222_a((idx_t)m);
        A336162_P2[m] = A335915_a((idx_t)m);
        ord[m - 1] = (idx_t)m;
    }
    qsort(ord, N, sizeof(idx_t), A336162_cmp);

    size_t first_of_n = N;
    for (size_t k = 0; k < N; k++) {
        idx_t cur = ord[k];
        bool newgroup = (k == 0) ||
            A336162_P1[cur] != A336162_P1[ord[k - 1]] ||
            A336162_P2[cur] != A336162_P2[ord[k - 1]];
        if (newgroup) isfirst[cur] = 1;
        if (cur == (idx_t)N) {
            /* group's first element is the nearest group start at or before k */
            size_t g = k;
            while (g > 0 &&
                   A336162_P1[ord[g - 1]] == A336162_P1[cur] &&
                   A336162_P2[ord[g - 1]] == A336162_P2[cur])
                g--;
            first_of_n = (size_t)ord[g];
        }
    }
    /* isfirst for groups after n's group is irrelevant; ensure all marked */
    seq_t res = 0;
    for (m = 1; m <= first_of_n; m++)
        if (isfirst[m]) res++;

    free(isfirst);
    free(ord);
    mem_free(A336162_P1);
    mem_free(A336162_P2);
    return res;
}
