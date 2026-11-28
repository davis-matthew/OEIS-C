/*
 * A130246  Partial sums of A130245.
 * https://oeis.org/A130246
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 1 + (n+1)*A130245(n) - A000032(A130245(n)+1) for n=0 or
 *            n>=2; a(1) = 1
 * Range:     u8 n <= 40, u16 n <= 2500, u32 n <= 2500, u64 n <= 2500,
 *            u128 n <= 2500, big any n
 * Validated: full, pass, 2501 terms through n = 2500 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A130245_a(idx_t n)
{
    idx_t count;
    uint64_t prev, curr, next;
    if (n >= 2) count = 2;
    else if (n == 1) return 1;
    else return 0;
    prev = 2; curr = 1;
    while (1) {
        next = prev + curr;
        if (next < prev) break;
        if (next > (uint64_t)n) break;
        count++;
        prev = curr;
        curr = next;
    }
    return count;
}

static seq_t A000032_a(idx_t n)
{
    seq_t x = 2, y = 1, t;
    idx_t i;
    if (n == 0)
        return x;
    for (i = 1; i < n; i++) {
        t = x + y;
        x = y;
        y = t;
    }
    return y;
}

seq_t a(idx_t n)
{
    idx_t c;
    if (n == 0) return (seq_t)0;
    if (n == 1) return (seq_t)1;
    c = A130245_a(n);
    return (seq_t)1 + ((seq_t)n + (seq_t)1) * (seq_t)c - A000032_a(c + 1);
}
