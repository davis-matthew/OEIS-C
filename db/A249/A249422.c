/*
 * A249422  Transpose of square array A249421.
 * https://oeis.org/A249422
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   A(i,j) = A249421 with i,j swapped; for the p_i-th prime p and
 *            k=j-1, exponent of p in prod_{t=0..k} C(k,t) = (k+1)*v_p(k!) -
 *            2*sum_{t=0..k} v_p(t!); read by antidiagonals (transpose)
 * Range:     u8 n <= 120, u16 n <= 120, u32 n <= 120, u64 n <= 120,
 *            u128 n <= 120, big any n
 * Validated: partial, pass, 120 terms through n = 120 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t A249422_nth_prime(uint64_t k)
{
    uint64_t c = 1, cnt = 0;
    while (cnt < k) {
        ++c;
        bool ok = true;
        for (uint64_t d = 2; d * d <= c; ++d)
            if (c % d == 0) { ok = false; break; }
        if (ok) ++cnt;
    }
    return c;
}

seq_t a(idx_t n)
{
    idx_t s = 2;
    while ((s - 1) * s / 2 < n) ++s;
    idx_t prev = (s - 2) * (s - 1) / 2;
    idx_t offset = n - prev - 1;
    idx_t i = offset + 1;
    idx_t j = (s - 1) - offset;
    /* transpose: swap roles */
    idx_t pi = j;
    idx_t k = i - 1;

    uint64_t p = A249422_nth_prime(pi);

    seq_t sum = 0, vf = 0;
    for (idx_t t = 1; t <= k; ++t) {
        idx_t tmp = t;
        while (tmp % p == 0) { ++vf; tmp /= p; }
        sum += vf;
    }
    return (seq_t)(k + 1) * vf - (seq_t)2 * sum;
}
