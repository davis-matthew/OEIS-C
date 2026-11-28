/*
 * A269176  Numbers not present in A269174; indices of zeros in A269175.
 * https://oeis.org/A269176
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th number m >= 0 not of the form A269174(k) = (k OR 2k)
 *            AND ((k XOR 2k) OR (k XOR 4k)); found by a sieve over k <
 *            2^(m-1) for values < 2^m, doubling m until enough terms exist
 * Range:     u8 n <= 155, u16 n <= 11672, u32 n <= 11672, u64 n <= 11672,
 *            u128 n <= 11672, big any n
 * Validated: full, pass, 11672 terms through n = 11672 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t *A269176_terms = 0;
static uint64_t A269176_cnt = 0;

static uint64_t A269176_f(uint64_t k)
{
    uint64_t two = k << 1;
    uint64_t four = k << 2;
    return (k | two) & ((k ^ two) | (k ^ four));
}

static void A269176_build(unsigned m)
{
    uint64_t size = (uint64_t)1 << m;
    unsigned char *mark = (unsigned char *)calloc((size_t)size, 1);
    uint64_t k, v, c = 0;
    if (!mark) return;
    for (k = 0; k < size / 2; k++) {
        v = A269176_f(k);
        if (v < size) mark[v] = 1;
    }
    for (v = 1; v < size; v++)
        if (!mark[v]) c++;
    free(A269176_terms);
    A269176_terms = (uint64_t *)malloc((size_t)(c ? c : 1) * sizeof(uint64_t));
    c = 0;
    for (v = 1; v < size; v++)
        if (!mark[v]) A269176_terms[c++] = v;
    A269176_cnt = c;
    free(mark);
}

seq_t a(idx_t n)
{
    unsigned m = 4;
    uint64_t want = (uint64_t)n;
    if (A269176_cnt < want || !A269176_terms) {
        for (;;) {
            A269176_build(m);
            if (A269176_cnt >= want || m >= 34) break;
            m++;
        }
    }
    if (want == 0 || want > A269176_cnt) return (seq_t)0;
    return (seq_t)A269176_terms[want - 1];
}
