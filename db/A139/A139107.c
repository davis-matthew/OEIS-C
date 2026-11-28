/*
 * A139107  Bisection of A139102.
 * https://oeis.org/A139107
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A139102(2n-1); A139102(m) = binary string of length
 *            prime(m)-1 over 1..prime(m)-1, bit 0 for primes, 1 for nonprimes
 *            (computed by a sieve)
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 6, u64 n <= 9, u128 n <= 13,
 *            big any n
 * Validated: partial, pass, 13 terms through n = 13 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    uint64_t m = 2 * (uint64_t)n - 1;
    size_t limit;
    if (m < 6) limit = 15;
    else {
        double nn = (double)m;
        limit = (size_t)(nn * (log(nn) + log(log(nn))) + 3.0) + 1;
    }
    char *comp = (char *)malloc(limit + 1);
    if (!comp) return (seq_t)0;
    for (size_t i = 0; i <= limit; i++) comp[i] = 0;
    comp[0] = 1;
    if (limit >= 1) comp[1] = 1;
    for (size_t i = 2; i * i <= limit; i++)
        if (!comp[i])
            for (size_t j = i * i; j <= limit; j += i) comp[j] = 1;

    uint64_t cnt = 0;
    size_t p = 0;
    for (size_t i = 2; i <= limit; i++) {
        if (!comp[i]) {
            cnt++;
            if (cnt == m) { p = i; break; }
        }
    }
    seq_t res = 0;
    for (size_t i = 1; i + 1 <= p; i++) {
        res = res << 1;
        if (comp[i]) res = res | 1;
    }
    free(comp);
    return res;
}
