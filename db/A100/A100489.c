/*
 * A100489  Decimal equivalents of numbers in A100751.
 * https://oeis.org/A100489
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = binary value of the n bits starting at (0-based) position
 *            n(n-1)/2 of the stream 1 10 11 100 101 ... (concatenated binary
 *            naturals)
 * Range:     u8 n <= 9, u16 n <= 17, u32 n <= 32, u64 n <= 64, u128 n <= 128,
 *            big any n
 * Validated: full, pass, 3300 terms through n = 3300 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    uint64_t s = N * (N - 1) / 2;
    uint64_t L = 1;
    for (;;) {
        uint64_t cnt = L * ((uint64_t)1 << (L - 1));
        if (s < cnt) break;
        s -= cnt;
        L++;
    }
    uint64_t num = ((uint64_t)1 << (L - 1)) + s / L;
    uint64_t off = s % L;
    seq_t value = 0;
    for (uint64_t i = 0; i < N; i++) {
        unsigned bit = (unsigned)((num >> (L - 1 - off)) & 1);
        value = value * 2 + (seq_t)bit;
        off++;
        if (off == L) {
            off = 0;
            num++;
            if ((num & (num - 1)) == 0) L++;
        }
    }
    return value;
}
