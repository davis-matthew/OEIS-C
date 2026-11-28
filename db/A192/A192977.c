/*
 * A192977  Number of times 9*n occurs in A068395.
 * https://oeis.org/A192977
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = number of primes p with p - digitsum(p) = 9n. Since p -
 *            digitsum(p) = 9*g(q) with q = floor(p/10) and g(q) = q +
 *            floor(q/10) + floor(q/100) + ..., g is strictly increasing. So
 *            a(n) = number of primes in [10q, 10q+9] for the unique q with
 *            g(q) = n (0 if no such q exists)
 * Range:     u8 n <= 26, u16 n <= 7279, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   is_prime_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/is_prime_seq.h"

static seq_t A192977_g(seq_t q)
{
    seq_t s = 0;
    while (q > 0) {
        s += q;
        q /= 10;
    }
    return s;
}

seq_t a(idx_t n)
{
    seq_t target = (seq_t)n;
    seq_t lo = 0, hi = target;  /* g(q) >= q, so q <= n */
    while (lo < hi) {
        seq_t mid = lo + (hi - lo) / 2;
        if (A192977_g(mid) < target) lo = mid + 1;
        else hi = mid;
    }
    if (A192977_g(lo) != target) return 0;
    seq_t cnt = 0;
    seq_t base = lo * 10;
    for (int d = 0; d < 10; d++) {
        seq_t m = base + d;
        if (m >= 2 && is_prime_seq(m)) cnt++;
    }
    return cnt;
}
