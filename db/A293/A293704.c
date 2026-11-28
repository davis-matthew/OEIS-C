/*
 * A293704  a(n) is the shift of the longest palindromic subsequence in the
 *          first n terms of A293700.
 * https://oeis.org/A293704
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = (start-1) - (n - end) for the leftmost longest
 *            palindromic run (contiguous) of first differences d(1..n) of
 *            A293698 (A293700); computed with Manacher's algorithm
 * Range:     i8 n <= 1284, i16 n <= 10000, i32 n <= 10000, i64 n <= 10000,
 *            i128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <math.h>

static uint64_t *A293704_pos = NULL;
static uint64_t A293704_len = 0, A293704_cap = 0, A293704_next = 1;

static void A293704_fill(uint64_t need)
{
    while (A293704_len < need) {
        double t = tan((double)A293704_next);
        if (t >= 1.0 && t < 2.0) {
            if (A293704_len == A293704_cap) {
                uint64_t nc = A293704_cap ? A293704_cap * 2 : 64;
                uint64_t *tmp = (uint64_t *)realloc(A293704_pos, nc * sizeof(uint64_t));
                if (!tmp) return;
                A293704_pos = tmp;
                A293704_cap = nc;
            }
            A293704_pos[A293704_len++] = A293704_next;
        }
        ++A293704_next;
    }
}

seq_t a(idx_t n)
{
    long long N = (long long)n;
    A293704_fill((uint64_t)N + 1);
    if (A293704_len < (uint64_t)N + 1) return (seq_t)0;
    long long *s = (long long *)malloc(sizeof(long long) * N);
    long long *d1 = (long long *)malloc(sizeof(long long) * N);
    long long *d2 = (long long *)malloc(sizeof(long long) * N);
    long long i, l, r, k;
    for (i = 0; i < N; i++)
        s[i] = (long long)(A293704_pos[i + 1] - A293704_pos[i]);
    l = 0; r = -1;
    for (i = 0; i < N; i++) {
        k = (i > r) ? 1 : (d1[l + r - i] < r - i + 1 ? d1[l + r - i] : r - i + 1);
        while (i - k >= 0 && i + k < N && s[i - k] == s[i + k]) k++;
        d1[i] = k;
        if (i + k - 1 > r) { l = i - k + 1; r = i + k - 1; }
    }
    l = 0; r = -1;
    for (i = 0; i < N; i++) {
        k = (i > r) ? 0 : (d2[l + r - i + 1] < r - i + 1 ? d2[l + r - i + 1] : r - i + 1);
        while (i + k < N && i - k - 1 >= 0 && s[i + k] == s[i - k - 1]) k++;
        d2[i] = k;
        if (i + k - 1 > r) { l = i - k; r = i + k - 1; }
    }
    long long bestLen = 0, bestStart = 0;
    for (i = 0; i < N; i++) {
        long long len = 2 * d1[i] - 1, st = i - d1[i] + 1;
        if (len > bestLen || (len == bestLen && st < bestStart)) { bestLen = len; bestStart = st; }
        if (d2[i] > 0) {
            len = 2 * d2[i]; st = i - d2[i];
            if (len > bestLen || (len == bestLen && st < bestStart)) { bestLen = len; bestStart = st; }
        }
    }
    free(s); free(d1); free(d2);
    long long left = bestStart, right = N - (bestStart + bestLen);
    return (seq_t)(left - right);
}
