/*
 * A151748  If the first two terms of the rows of the triangle in A151747 are
 *          omitted, this is what the rows converge to.
 * https://oeis.org/A151748
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2*A151747(n+2) + A151747(n+3), where A151747 satisfies
 *            A(0)=0, A(1)=1, A(2)=3, A(3)=5, A(2^i)=1+(3i+1)*2^(i-2),
 *            A(2^i+1)=3+3*2^(i-1), A(2^(i+1)-1)=2A(2^i-1)+A(2^i)-1, and
 *            A(2^i+j)=2A(j)+A(j+1) otherwise
 * Range:     u8 n <= 26, u16 n <= 58, u32 n <= 58, u64 n <= 58, u128 n <= 58,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 58 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A151747_a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (n <= 3) return (seq_t)2 * (seq_t)n - 1;
    unsigned i = 0;
    while (((idx_t)1 << (i + 1)) <= n) i++;
    idx_t base = (idx_t)1 << i;
    idx_t j = n - base;
    if (j == 0)
        return (seq_t)1 + (seq_t)(3 * i + 1) * (((seq_t)1) << (i - 2));
    if (j == 1)
        return (seq_t)3 + (seq_t)3 * (((seq_t)1) << (i - 1));
    if (j == base - 1)
        return (seq_t)2 * A151747_a(j) + A151747_a(j + 1) - 1;
    return (seq_t)2 * A151747_a(j) + A151747_a(j + 1);
}

seq_t a(idx_t n)
{
    return (seq_t)2 * A151747_a(n + 2) + A151747_a(n + 3);
}
