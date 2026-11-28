/*
 * A392617  Main diagonal of A255741.
 * https://oeis.org/A392617
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A255741(n,n) = 1 + Sum_{j=1..n-1}
 *            (n-1)*(n-2)^(A000120(j)-1) for n>=2; a(1) = 1
 * Range:     u8 n <= 7, u16 n <= 16, u32 n <= 62, u64 n <= 256,
 *            u128 n <= 3071, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)1;

    idx_t cnt[65];
    for (int i = 0; i < 65; i++) cnt[i] = 0;
    for (idx_t j = 1; j < n; j++)
        cnt[__builtin_popcountll((unsigned long long)j)]++;

    seq_t res = 1;
    seq_t base = (seq_t)n - 1;
    seq_t mult = (seq_t)n - 2;
    seq_t pw = 1; /* mult^(p-1) */
    for (int p = 1; p < 65; p++) {
        if (p > 1) pw = pw * mult;
        if (cnt[p]) res += (seq_t)cnt[p] * base * pw;
        else {
            /* no more popcounts beyond the bit length of n-1 */
            if (p > 1 && (((idx_t)1 << (p - 1 < 63 ? p - 1 : 63)) > n)) break;
        }
    }
    return res;
}
