/*
 * A030499  Position of n-th 3 in A030496.
 * https://oeis.org/A030499
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k! + r*k + i, where block k>=3 (holding k! threes, one
 *            per permutation of 1..k in A030496) contains the n-th 3, r is
 *            its antilexicographic permutation index in that block, and i is
 *            the 0-based position of 3 inside that permutation
 * Range:     u8 n <= 57, u16 n <= 57, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

typedef unsigned __int128 A030499_u128;

seq_t a(idx_t n)
{
    A030499_u128 fact[24];
    fact[0] = 1;
    for (int i = 1; i < 24; ++i) fact[i] = fact[i - 1] * (A030499_u128)i;

    int k = 3;
    A030499_u128 before = 0;
    A030499_u128 f = fact[3];
    while ((A030499_u128)n > before + f) {
        before += f;
        ++k;
        f = fact[k];
    }
    A030499_u128 r = (A030499_u128)n - 1 - before;   /* antilex perm index */
    A030499_u128 R = f - 1 - r;                      /* lexicographic rank */

    int digits[32];
    for (int i = 0; i < k; ++i) digits[i] = i + 1;
    int pos = 0;
    for (int i = 0; i < k; ++i) {
        A030499_u128 fb = fact[k - 1 - i];
        int idx = (int)(R / fb);
        R %= fb;
        int val = digits[idx];
        if (val == 3) { pos = i; break; }
        for (int j = idx; j + 1 < k - i; ++j) digits[j] = digits[j + 1];
    }

    seq_t fk = 1;
    for (int j = 2; j <= k; ++j) fk *= (seq_t)j;
    return fk + (seq_t)(idx_t)r * (seq_t)k + (seq_t)pos;
}
