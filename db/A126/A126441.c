/*
 * A126441  Tabular arrangement of the natural numbers: the row on which any
 *          nonzero term a(n) appears in is A053645(a(n))=A053645(n+1), and
 *          the column is A161511(a(n)). Table is presented by columns with
 *          2^{k-1} items in column k, unused positions are filled with 0's.
 * https://oeis.org/A126441
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   with m=n+1, c=floor(log2 m), r=m-2^c (=A053645(n+1)):
 *            a(n)=2^(L+z)+r, where L=bitlength(r), z=c-zeros(r)-A161511(r),
 *            if z>=0; else a(n)=0
 * Range:     u8 n <= 254, u16 n <= 65534, u32 n <= 65534, u64 n <= 65534,
 *            u128 n <= 65534, big any n
 * Validated: full, pass, 65535 terms through n = 65534 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    uint64_t m = (uint64_t)n + 1;
    int c = 63 - __builtin_clzll(m);
    uint64_t r = m - ((uint64_t)1 << c);

    int L = 0;
    if (r) L = 64 - __builtin_clzll(r);

    long long ones = 0, zeros = 0, pairs = 0;
    for (int i = L - 1; i >= 0; --i) {
        if ((r >> i) & 1ULL) ones++;
        else { zeros++; pairs += ones; }
    }
    pairs += ones; /* trailing zero of 2r */

    long long z = (long long)c - zeros - pairs;
    if (z < 0) return (seq_t)0;
    return (((seq_t)1) << (int)(L + z)) + (seq_t)r;
}
