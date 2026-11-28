/*
 * A222493  a(n) = A133500(A221221(n)).
 * https://oeis.org/A222493
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, look
 * Formula:   a(n) = A133500(A221221(n)), where A221221(n) is the n-th m >= 0
 *            with powertrain(m) = powertrain(reverse(m)). Computed by an
 *            incremental cached search
 * Range:     u8 n <= 16, u16 n <= 19, u32 n <= 268, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

typedef unsigned __int128 u128_t_c222493;

static u128_t_c222493 A222493_pt128(uint64_t m)
{
    if (m == 0) return 0;
    int dg[24];
    int d = 0;
    while (m > 0) { dg[d++] = (int)(m % 10); m /= 10; }
    u128_t_c222493 r = 1;
    int i;
    for (i = d - 1; i >= 1; i -= 2) {
        int b = dg[i], e = dg[i - 1];
        u128_t_c222493 p = 1;
        int k;
        for (k = 0; k < e; k++) p *= (u128_t_c222493)b;
        r *= p;
    }
    if (d % 2 == 1) r *= (u128_t_c222493)dg[0];
    return r;
}

static uint64_t A222493_rev(uint64_t m)
{
    uint64_t r = 0;
    while (m > 0) { r = r * 10 + m % 10; m /= 10; }
    return r;
}

static seq_t A222493_ptseq(uint64_t m)
{
    if (m == 0) return (seq_t)0;
    int dg[24];
    int d = 0;
    while (m > 0) { dg[d++] = (int)(m % 10); m /= 10; }
    seq_t r = 1;
    int i;
    for (i = d - 1; i >= 1; i -= 2) {
        int b = dg[i], e = dg[i - 1];
        int k;
        for (k = 0; k < e; k++) r *= (seq_t)b;
    }
    if (d % 2 == 1) r *= (seq_t)dg[0];
    return r;
}

seq_t a(idx_t n)
{
    static uint64_t *terms = 0;
    static size_t cnt = 0, cap = 0;
    static uint64_t next = 0;
    if (n < 1) return (seq_t)0;
    while (cnt < (size_t)n) {
        uint64_t m = next++;
        if (A222493_pt128(m) == A222493_pt128(A222493_rev(m))) {
            if (cnt == cap) {
                cap = cap ? cap * 2 : 1024;
                terms = (uint64_t *)realloc(terms, cap * sizeof(uint64_t));
            }
            terms[cnt++] = m;
        }
    }
    return A222493_ptseq(terms[n - 1]);
}
