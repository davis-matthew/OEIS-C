/*
 * A293701  a(n) is the length of the longest palindromic subsequence in the
 *          first n terms of A293700.
 * https://oeis.org/A293701
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = length of the longest palindromic run (contiguous block)
 *            among the first n terms of A293700 (first differences of the i
 *            with floor(tan(i))=1); computed by search plus Manacher's
 *            algorithm
 * Range:     u8 n <= 261, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <math.h>
#include <stdlib.h>
#include <stdint.h>

static uint64_t *A293701_hits = NULL;
static uint64_t A293701_len = 0;
static uint64_t A293701_cap = 0;
static uint64_t A293701_next = 1;

static void A293701_fill(uint64_t need)
{
    while (A293701_len < need) {
        double t = tan((double)A293701_next);
        if (t >= 1.0 && t < 2.0) {
            if (A293701_len == A293701_cap) {
                uint64_t nc = A293701_cap ? A293701_cap * 2 : 64;
                uint64_t *tmp = (uint64_t *)realloc(A293701_hits, nc * sizeof(uint64_t));
                if (!tmp) return;
                A293701_hits = tmp;
                A293701_cap = nc;
            }
            A293701_hits[A293701_len++] = A293701_next;
        }
        ++A293701_next;
    }
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    if (m == 0) return (seq_t)0;
    A293701_fill(m + 1);
    if (A293701_len < m + 1) return (seq_t)0;

    long long N = (long long)m;
    long long *s = (long long *)malloc(sizeof(long long) * (size_t)N);
    long long *d1 = (long long *)malloc(sizeof(long long) * (size_t)N);
    long long *d2 = (long long *)malloc(sizeof(long long) * (size_t)N);
    if (!s || !d1 || !d2) { free(s); free(d1); free(d2); return (seq_t)0; }

    for (long long i = 0; i < N; i++)
        s[i] = (long long)(A293701_hits[i + 1] - A293701_hits[i]);

    long long best = 1;
    long long l = 0, r = -1;
    for (long long i = 0; i < N; i++) {
        long long k = 1;
        if (i <= r) {
            k = d1[l + r - i];
            if (k > r - i + 1) k = r - i + 1;
        }
        while (i - k >= 0 && i + k < N && s[i - k] == s[i + k]) k++;
        d1[i] = k;
        if (2 * k - 1 > best) best = 2 * k - 1;
        if (i + k - 1 > r) { l = i - k + 1; r = i + k - 1; }
    }
    l = 0; r = -1;
    for (long long i = 0; i < N; i++) {
        long long k = 0;
        if (i <= r) {
            k = d2[l + r - i + 1];
            if (k > r - i + 1) k = r - i + 1;
        }
        while (i + k < N && i - k - 1 >= 0 && s[i + k] == s[i - k - 1]) k++;
        d2[i] = k;
        if (2 * k > best) best = 2 * k;
        if (i + k - 1 > r) { l = i - k; r = i + k - 1; }
    }

    free(s); free(d1); free(d2);
    return (seq_t)best;
}
