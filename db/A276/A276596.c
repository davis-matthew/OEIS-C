/*
 * A276596  Least k such that A276502(k) = n.
 * https://oeis.org/A276596
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, more
 * Formula:   a(n) = least k such that A276502(k) = n; computed by a memoized
 *            forward search over k, evaluating A276502 directly
 * Range:     u8 none, u16 n <= 6, u32 n <= 8, u64 n <= 8, u128 n <= 8,
 *            big any n
 * Validated: partial, pass, 8 terms through n = 8 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

typedef unsigned __int128 A276502_u128;

static seq_t A276502_a(idx_t n)
{
    unsigned int freq[10] = {0,0,0,0,0,0,0,0,0,0};
    unsigned int D = 0;
    A276502_u128 S = 0;
    idx_t t = n;
    do {
        unsigned int d = (unsigned int)(t % 10);
        freq[d]++;
        S += d;
        t /= 10;
        D++;
    } while (t > 0);

    A276502_u128 mult = 1, tot = 0;
    for (int d = 0; d < 10; ++d) {
        for (unsigned int i = 1; i <= freq[d]; ++i) {
            tot++;
            mult = mult * tot / i;
        }
    }
    A276502_u128 R = 0;
    for (unsigned int i = 0; i < D; ++i) R = R * 10 + 1;
    A276502_u128 M = R * (mult * S / D);

    A276502_u128 P = 1;
    unsigned int m = 0;
    for (int d = 1; d < 10; ++d) {
        m += freq[d];
        for (unsigned int i = 2; i <= freq[d]; ++i) P *= i;
    }
    unsigned int f0 = freq[0];
    A276502_u128 Q = M * P;

    A276502_u128 Rm = 0;
    for (unsigned int i = 0; i < D; ++i) Rm = (Rm * 10 + 1) % M;

    for (uint64_t k = 1; k < 100000000ULL; ++k) {
        Rm = (Rm * 10 + 1) % M;
        A276502_u128 num = S % Q;
        for (unsigned int j = 1; j < m; ++j) {
            A276502_u128 fac = ((A276502_u128)f0 + k + j) % Q;
            num = (num * fac) % Q;
        }
        A276502_u128 Wm = (num / P) % M;
        if ((Rm * Wm) % M == 0) return (seq_t)k;
    }
    return 0;
}

#define A276596_TAB 1024

static uint64_t A276596_first[A276596_TAB];
static uint64_t A276596_scanned = 0;

seq_t a(idx_t n)
{
    if (n >= A276596_TAB) {
        for (idx_t k = 1;; ++k) {
            if (A276502_a(k) == (seq_t)n) return (seq_t)k;
        }
    }
    while (A276596_first[n] == 0) {
        A276596_scanned++;
        seq_t r = A276502_a((idx_t)A276596_scanned);
        if (r < (seq_t)A276596_TAB) {
            unsigned int ri = (unsigned int)r;
            if (A276596_first[ri] == 0) A276596_first[ri] = A276596_scanned;
        }
    }
    return (seq_t)A276596_first[n];
}
