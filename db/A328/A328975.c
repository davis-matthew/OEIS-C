/*
 * A328975  Numbers whose trajectory under repeated application of the map in
 *          A053392 increases without limit.
 * https://oeis.org/A328975
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th number m such that iterating A053392 from m grows
 *            without limit. Computed by simulating the trajectory on digit
 *            strings. It reports "blows up" when the length exceeds 60
 *            digits, an internal 999 appears, or too many steps pass. It
 *            reports "bounded" when a single digit (-> 0) or a repea...
 * Range:     u8 none, u16 n <= 33909, u32 n <= 33909, u64 n <= 33909,
 *            u128 n <= 33909, big any n
 * Validated: full, pass, 33909 terms through n = 33909 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define A328975_MAXSTEP 1500
#define A328975_W 128
#define A328975_LIM 60

static unsigned char A328975_hist[A328975_MAXSTEP][A328975_W];
static int A328975_hlen[A328975_MAXSTEP];

static bool A328975_blows(uint64_t m)
{
    unsigned char cur[A328975_W], nxt[A328975_W];
    int L = 0, i, step;
    unsigned char tmp[24];
    int t = 0;
    while (m > 0) { tmp[t++] = (unsigned char)(m % 10); m /= 10; }
    for (i = 0; i < t; i++) cur[i] = tmp[t - 1 - i];
    L = t;
    for (step = 0; step < A328975_MAXSTEP; step++) {
        int j, k;
        if (L < 2) return false;
        /* internal 999 */
        for (i = 1; i + 3 < L; i++)
            if (cur[i] == 9 && cur[i + 1] == 9 && cur[i + 2] == 9) return true;
        /* cycle check */
        for (j = 0; j < step; j++)
            if (A328975_hlen[j] == L && memcmp(A328975_hist[j], cur, (size_t)L) == 0)
                return false;
        memcpy(A328975_hist[step], cur, (size_t)L);
        A328975_hlen[step] = L;
        k = 0;
        for (i = 0; i + 1 < L; i++) {
            int s = cur[i] + cur[i + 1];
            if (s >= 10) { nxt[k++] = (unsigned char)(s / 10); nxt[k++] = (unsigned char)(s % 10); }
            else nxt[k++] = (unsigned char)s;
        }
        L = k;
        memcpy(cur, nxt, (size_t)L);
        if (L > A328975_LIM) return true;
    }
    return true;
}

seq_t a(idx_t n)
{
    static uint64_t *terms = 0;
    static size_t cnt = 0, cap = 0;
    static uint64_t next = 1;
    while (cnt < (size_t)n) {
        if (A328975_blows(next)) {
            if (cnt == cap) {
                cap = cap ? cap * 2 : 1024;
                terms = (uint64_t *)realloc(terms, cap * sizeof(uint64_t));
            }
            terms[cnt++] = next;
        }
        next++;
    }
    return (seq_t)terms[n - 1];
}
