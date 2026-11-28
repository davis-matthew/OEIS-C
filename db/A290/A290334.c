/*
 * A290334  Numbers that are not the sum of three or fewer terms from A020330.
 * https://oeis.org/A290334
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   sieve search -- a(n) is the n-th positive integer that is not a
 *            sum of at most three terms of A020330 (numbers k*(2^L+1) with
 *            2^(L-1) <= k < 2^L)
 * Range:     u8 n <= 91, u16 n <= 9941, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static unsigned long long *A290334_list = NULL;
static unsigned long long A290334_cnt = 0;
static unsigned long long A290334_lim = 0;

static void A290334_build(unsigned long long LIM)
{
    unsigned long long nt = 0, cap = 0, i, j, x, cnt;
    unsigned L;
    unsigned long long *terms;
    unsigned char *s2, *s3;

    /* count A020330 terms <= LIM */
    for (L = 1; L < 40; L++) {
        unsigned long long p = 1ULL << L, m;
        if ((p >> 1) * (p + 1) > LIM) break;
        for (m = p >> 1; m < p; m++) {
            if (m * (p + 1) > LIM) break;
            cap++;
        }
    }
    terms = (unsigned long long *)malloc(sizeof(unsigned long long) * (cap + 1));
    if (!terms) return;
    for (L = 1; L < 40; L++) {
        unsigned long long p = 1ULL << L, m;
        if ((p >> 1) * (p + 1) > LIM) break;
        for (m = p >> 1; m < p; m++) {
            unsigned long long v = m * (p + 1);
            if (v > LIM) break;
            if (nt < cap) terms[nt++] = v;
        }
    }

    s2 = (unsigned char *)calloc((size_t)(LIM + 1), 1);
    s3 = (unsigned char *)calloc((size_t)(LIM + 1), 1);
    if (!s2 || !s3) {
        free(terms); free(s2); free(s3);
        return;
    }
    s2[0] = 1;
    for (i = 0; i < nt; i++) {
        s2[terms[i]] = 1;
        for (j = i; j < nt; j++) {
            unsigned long long v = terms[i] + terms[j];
            if (v > LIM) break;
            s2[v] = 1;
        }
    }
    memcpy(s3, s2, (size_t)(LIM + 1));
    for (i = 0; i < nt; i++) {
        unsigned long long t = terms[i];
        for (x = 0; x + t <= LIM; x++)
            if (s2[x]) s3[x + t] = 1;
    }

    cnt = 0;
    for (x = 1; x <= LIM; x++)
        if (!s3[x]) cnt++;

    free(A290334_list);
    A290334_list = (unsigned long long *)malloc(sizeof(unsigned long long) * (cnt + 1));
    A290334_cnt = 0;
    if (A290334_list) {
        for (x = 1; x <= LIM; x++)
            if (!s3[x]) A290334_list[A290334_cnt++] = x;
    }

    free(terms);
    free(s2);
    free(s3);
    A290334_lim = LIM;
}

seq_t a(idx_t n)
{
    unsigned long long lim;
    if (A290334_lim == 0) A290334_build(1ULL << 16);
    lim = A290334_lim ? A290334_lim : (1ULL << 16);
    while (A290334_cnt < n) {
        if (lim >= (1ULL << 27)) return (seq_t)0;
        lim *= 2;
        A290334_build(lim);
        if (A290334_lim != lim) return (seq_t)0;
    }
    return (seq_t)A290334_list[n - 1];
}
