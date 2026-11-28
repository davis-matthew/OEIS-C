/*
 * A159945  Let f be defined as in A159885. Then a(n) =
 *          max{A000120(f^i(2n+1)): 1 <= i <= A159885(n)}.
 * https://oeis.org/A159945
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = max{popcount(f^i(2n+1)) : 1 <= i <= A159885(n)}, f(m) =
 *            odd part of (3m+1)/2; A159885(n) = least k with
 *            popcount(f^k(2n+1)) <= popcount(n)
 * Range:     u8 n <= 19, u16 n <= 2572, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A159945_pop(seq_t x)
{
    int c = 0;
    while (x) {
        x &= x - 1;
        ++c;
    }
    return c;
}

static seq_t A159945_f(seq_t m)
{
    seq_t x = (m * 3 + 1) / 2;
    while ((x & 1) == 0) x >>= 1;
    return x;
}

seq_t a(idx_t n)
{
    seq_t cur = (seq_t)n * 2 + 1;
    int pc_n = A159945_pop((seq_t)n);
    int best = 0;
    do {
        cur = A159945_f(cur);
        int p = A159945_pop(cur);
        if (p > best) best = p;
    } while (A159945_pop(cur) > pc_n);
    return (seq_t)best;
}
