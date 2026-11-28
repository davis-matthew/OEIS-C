/*
 * A054633  Partial sums of A030190.
 * https://oeis.org/A054633
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = Sum_{k=0..n} A030190(k), the number of 1 bits among the
 *            first n+1 bits of the binary Champernowne word; computed block
 *            by block by bit length
 * Range:     u8 n <= 255, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A054633_ones_below(seq_t q)
{
    /* total number of 1 bits in 0..q-1 */
    seq_t total = 0;
    for (unsigned k = 0; ((seq_t)1 << k) < q; k++) {
        seq_t half = ((seq_t)1) << k;
        seq_t period = half * 2;
        seq_t full = q / period;
        seq_t r = q % period;
        total += full * half;
        if (r > half)
            total += r - half;
    }
    return total;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return 0;
    seq_t rem = (seq_t)n;      /* number of bits after the leading 0 that are included */
    seq_t ones = 0;
    unsigned len = 1;
    while (1) {
        seq_t count = ((seq_t)1) << (len - 1);
        seq_t bits = count * len;
        if (rem < bits)
            break;
        rem -= bits;
        ones += count + (seq_t)(len - 1) * (count / 2);
        if (len == 1)
            ones = 1;
        len++;
    }
    seq_t q = rem / len;
    unsigned r = (unsigned)(rem % len);
    /* q full numbers: 2^(len-1) .. 2^(len-1)+q-1 */
    ones += q + A054633_ones_below(q);
    if (r > 0) {
        seq_t x = (((seq_t)1) << (len - 1)) + q;
        x >>= (len - r);
        while (x > 0) {
            ones += x & 1;
            x >>= 1;
        }
    }
    return ones;
}
