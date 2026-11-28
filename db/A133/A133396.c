/*
 * A133396  Row sums in A133397.
 * https://oeis.org/A133396
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} prime(n+1)^k * prime(n)^(k*(k-1)/2), with
 *            a(0) = 1 (row sums of A133397)
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 4, u64 n <= 5, u128 n <= 7,
 *            big any n
 * Validated: partial, pass, 9 terms through n = 8 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

static uint64_t A133396_nth_prime(uint64_t m) {
    /* m >= 1; prime(1)=2 */
    uint64_t cnt = 0, c = 1;
    while (cnt < m) {
        c++;
        bool ok = true;
        for (uint64_t d = 2; d * d <= c; d++) {
            if (c % d == 0) { ok = false; break; }
        }
        if (ok) cnt++;
    }
    return c;
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)1;
    seq_t p  = (seq_t)A133396_nth_prime((uint64_t)n);       /* prime(n)   */
    seq_t q  = (seq_t)A133396_nth_prime((uint64_t)n + 1);   /* prime(n+1) */
    seq_t term = 1;      /* T(n,0) */
    seq_t sum = 1;
    seq_t pw = 1;        /* prime(n)^(k-1) */
    for (idx_t k = 1; k <= n; k++) {
        term = term * q * pw;
        sum += term;
        pw = pw * p;
    }
    return sum;
}
