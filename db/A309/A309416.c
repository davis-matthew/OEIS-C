/*
 * A309416  a(n) = Sum_{k > 0} d^k(n), where d^k corresponds to the k-th
 *          iterate of A296239.
 * https://oeis.org/A309416
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k>0} d^k(n), d = A296239 (distance to nearest
 *            Fibonacci number); iterate d until reaching 0 and add up the
 *            values
 * Range:     u8 n <= 233, u16 n <= 10946, u32 n <= 10946, u64 n <= 10946,
 *            u128 n <= 10946, big any n
 * Validated: full, pass, 10947 terms through n = 10946 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

static seq_t A296239_a(seq_t target)
{
    seq_t prev = 0;
    seq_t curr = 1;
    while (curr < target) {
        seq_t next = prev + curr;
        prev = curr;
        curr = next;
    }
    seq_t lo = target - prev;
    seq_t hi = curr - target;
    return lo <= hi ? lo : hi;
}

seq_t a(idx_t n)
{
    seq_t x = (seq_t)n;
    seq_t sum = 0;
    while (x > 0) {
        x = A296239_a(x);
        sum += x;
    }
    return sum;
}
