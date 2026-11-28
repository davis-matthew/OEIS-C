/*
 * A344960  Positions in A341258 of the binary complement of the n-th word in
 *          A341258.
 * https://oeis.org/A344960
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   w(k) = 0 w(L(k)-k) if k in A000201 (k>=3), 1 w(2k-1-L(k)) if k
 *            in A001950, w(1)=0, w(2)=1; L(k)=floor(k*phi). a(n) = index k of
 *            the binary complement of w(n). The complement is rebuilt from
 *            its last digit upward: child of s with prefix bit 0 is L(s+1),
 *            with prefix bit 1 is L(s+1)+s+1
 * Range:     u8 n <= 5, u16 n <= 31, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 63 terms through n = 63 (2026-11-21)
 * Helpers:   isqrt_seq, isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128.h"
#include "../utils/isqrt_seq.h"

static uint64_t A344960_L(uint64_t k)
{
    unsigned __int128 K = (unsigned __int128)k;
    unsigned __int128 r = isqrt_u128(5 * K * K);
    return (uint64_t)((K + r) / 2);
}

static int A344960_bit(uint64_t k)
{
    return (A344960_L(k + 1) - A344960_L(k) == 2) ? 0 : 1;
}

static uint64_t A344960_parent(uint64_t k)
{
    uint64_t L = A344960_L(k);
    if (A344960_bit(k) == 0) return L - k;
    return 2 * k - 1 - L;
}

static seq_t A344960_Lseq(seq_t s)
{
    return (s + isqrt_seq(5 * s * s)) / 2;
}

seq_t a(idx_t n)
{
    int bits[160];
    int m = 0;
    uint64_t k = (uint64_t)n;
    while (k > 2) {
        bits[m++] = A344960_bit(k);
        k = A344960_parent(k);
    }
    int term = (k == 1) ? 0 : 1;
    /* complement */
    seq_t r = (term == 0) ? (seq_t)2 : (seq_t)1;
    for (int i = m - 1; i >= 0; i--) {
        seq_t l = A344960_Lseq(r + 1);
        if (bits[i] == 1) r = l; /* complement of 1 is 0 */
        else r = l + r + 1;      /* complement of 0 is 1 */
    }
    return r;
}
