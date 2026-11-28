/*
 * A160915  Row sums of triangle defined in A095181.
 * https://oeis.org/A160915
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n-1} (p + k*d) = n*p + d*n*(n-1)/2, where p =
 *            prime(n) and d is the least d >= 1 with p not dividing d such
 *            that p + j*d is composite for j = 1..n-1 (row n of A095181 is
 *            the arithmetic progression p, p+d, ..., p+(n-1)d; inferred from
 *            the listed terms, with a search for d)
 * Range:     u8 n <= 6, u16 n <= 21, u32 n <= 37, u64 n <= 37, u128 n <= 37,
 *            big any n
 * Validated: partial, pass, 37 terms through n = 37 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool sp_is_prime(uint64_t x)
{
    if (x < 2) return false;
    if (x < 4) return true;
    if (x % 2 == 0) return false;
    for (uint64_t i = 3; i * i <= x; i += 2)
        if (x % i == 0) return false;
    return true;
}

seq_t a(idx_t n)
{
    uint64_t cnt = 0, p = 1;
    while (cnt < (uint64_t)n) {
        p++;
        if (sp_is_prime(p)) cnt++;
    }
    uint64_t d = 1;
    if (n > 1) {
        for (d = 1;; d++) {
            if (d % p == 0) continue;
            bool ok = true;
            for (uint64_t j = 1; j < (uint64_t)n; j++) {
                if (sp_is_prime(p + j * d)) { ok = false; break; }
            }
            if (ok) break;
        }
    }
    seq_t N = (seq_t)n;
    seq_t tri = N * (N - 1) / 2;
    return N * (seq_t)p + (seq_t)d * tri;
}
