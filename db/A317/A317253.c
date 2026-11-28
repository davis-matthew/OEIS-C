/*
 * A317253  Indices m for which A317414(m) = 1.
 * https://oeis.org/A317253
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = floor(8*n/3) + A317627(n), with A317627 defined by its
 *            case-wise recursion on n mod 6
 * Range:     u8 n <= 60, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 60 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static long long A317253_d(idx_t n)
{
    while (1) {
        switch (n % 6) {
        case 0: n = n / 2; continue;
        case 1: return 2;
        case 4: return 1;
        case 3: { idx_t k = n / 6; return 1 - 2 * (long long)(k & 1); }
        case 2: { idx_t k = n / 6; return 3 - 2 * (long long)(k & 1); }
        default: { idx_t k = (n - 5) / 6; n = 3 * k + 2; continue; }
        }
    }
}

seq_t a(idx_t n)
{
    seq_t base = (seq_t)n * 8 / 3;
    long long d = A317253_d(n);
    if (d >= 0) return base + (seq_t)d;
    return base - (seq_t)(-d);
}
