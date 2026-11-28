/*
 * A302045  a(1) = 0, for n > 1, a(n) = A001511(A078898(n)); Number of
 *          instances of the smallest prime factor A020639(n) in nonstandard
 *          factorization of n that is based on the sieve of Eratosthenes
 *          (A083221).
 * https://oeis.org/A302045
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 0, for n > 1, a(n) = A001511(A078898(n)), where
 *            A078898(n) = number of m <= n with lpf(m) = lpf(n) = #{ j <= n/p
 *            : j = 1 or lpf(j) >= p }, p = A020639(n)
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static idx_t A302045_spf(idx_t n) {
    if (n % 2 == 0) return 2;
    for (idx_t d = 3; d <= n / d; d += 2)
        if (n % d == 0) return d;
    return n;
}

seq_t a(idx_t n) {
    if (n <= 1) return (seq_t)0;
    idx_t p = A302045_spf(n);
    idx_t lim = n / p;
    idx_t cnt = 0;
    for (idx_t j = 1; j <= lim; j++) {
        bool ok = true;
        if (j > 1) {
            if (j < p) ok = false;
            else {
                for (idx_t d = 2; d < p && d <= j / d; d++) {
                    if (j % d == 0) { ok = false; break; }
                }
            }
        }
        if (ok) cnt++;
    }
    seq_t result = 1;
    while ((cnt & 1) == 0) {
        result++;
        cnt >>= 1;
    }
    return result;
}
