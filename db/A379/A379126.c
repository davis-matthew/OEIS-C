/*
 * A379126  a(1) = 1; for n > 1, a(n) is the least number k such that
 *          A325567(k) = n, or 0 if no such number exists.
 * https://oeis.org/A379126
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1)=1; a(n) = n*m for the least m>=2 such that A325567(n*m) =
 *            n, i.e. gf2(A065621(n),m) = n*m with no smaller cofactor q<m
 *            working for k=n*m (search over m; 0 if none found within the
 *            bound)
 * Range:     u8 n <= 16, u16 n <= 256, u32 n <= 4096, u64 n <= 4096,
 *            u128 n <= 4096, big any n
 * Validated: full, pass, 4096 terms through n = 4096 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A379126_rev(idx_t d)
{
    idx_t low = d & (~d + 1);
    return d ^ ((d - low) << 1);
}

static idx_t A379126_gf2(idx_t i, idx_t j)
{
    idx_t r = 0;
    while (j) {
        if (j & 1) r ^= i;
        i <<= 1;
        j >>= 1;
    }
    return r;
}

static int A379126_bits(idx_t x)
{
    int b = 0;
    while (x) { b++; x >>= 1; }
    return b;
}

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)1;
    idx_t rn = A379126_rev(n);
    int bn = A379126_bits(rn);
    idx_t m;
    for (m = 2; m <= ((idx_t)1 << 22); m++) {
        if (bn + A379126_bits(m) > 62) break;
        idx_t k = n * m;
        if (A379126_gf2(rn, m) != k) continue;
        int ok = 1;
        idx_t q;
        for (q = 2; q < m; q++) {
            if (k % q) continue;
            if (A379126_gf2(A379126_rev(k / q), q) == k) { ok = 0; break; }
        }
        if (ok) return (seq_t)k;
    }
    return (seq_t)0;
}
