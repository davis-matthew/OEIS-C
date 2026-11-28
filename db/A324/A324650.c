/*
 * A324650  a(n) = A000010(A276086(n)).
 * https://oeis.org/A324650
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = phi(A276086(n)); with n = Sum_{k>=0} d_k*prime(k)# in
 *            primorial base, a(n) = Product_{k: d_k>0}
 *            (prime(k+1)-1)*prime(k+1)^(d_k-1)
 * Range:     u8 n <= 21, u16 n <= 87, u32 n <= 597, u64 n <= 2310,
 *            u128 n <= 2310, big any n
 * Validated: full, pass, 2311 terms through n = 2310 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A324650_next_prime(uint64_t p)
{
    uint64_t c = p + 1;
    for (;; c++) {
        uint64_t q;
        int ok = 1;
        for (q = 2; q * q <= c; q++) {
            if (c % q == 0) { ok = 0; break; }
        }
        if (ok && c >= 2) return c;
    }
}

seq_t a(idx_t n)
{
    seq_t result = 1;
    idx_t m = n;
    uint64_t p = 2;
    while (m > 0) {
        uint64_t d = (uint64_t)(m % p);
        m /= p;
        if (d > 0) {
            uint64_t i;
            result *= (seq_t)(p - 1);
            for (i = 1; i < d; i++)
                result *= (seq_t)p;
        }
        p = A324650_next_prime(p);
    }
    return result;
}
