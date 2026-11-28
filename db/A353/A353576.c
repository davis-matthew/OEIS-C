/*
 * A353576  Arithmetic derivative applied to the prime shadow of the primorial
 *          base exp-function: a(n) = A003415(A181819(A276086(n))).
 * https://oeis.org/A353576
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, look
 * Formula:   a(n) = A003415(A181819(A276086(n))); the exponents of A276086(n)
 *            are the primorial-base digits d_k of n, so A181819 = Prod
 *            prime(d_k) over nonzero digits, and A003415 of a product of
 *            primes p_i is Sum m/p_i with m the product
 * Range:     u8 n <= 148, u16 n <= 6928, u32 n <= 11550, u64 n <= 11550,
 *            u128 n <= 11550, big any n
 * Validated: full, pass, 11551 terms through n = 11550 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t sh_nth_prime(uint64_t k)
{
    uint64_t c = 1;
    uint64_t cnt = 0;
    while (cnt < k) {
        c++;
        bool ok = true;
        for (uint64_t d = 2; d * d <= c; d++) {
            if (c % d == 0) { ok = false; break; }
        }
        if (ok) cnt++;
    }
    return c;
}

seq_t a(idx_t n)
{
    uint64_t fac[64];
    int cnt = 0;
    uint64_t rem = (uint64_t)n;
    uint64_t base = 2;   /* prime(k+1) for digit position k */
    uint64_t pk = 2;
    while (rem > 0) {
        uint64_t d = rem % pk;
        rem /= pk;
        if (d > 0 && cnt < 64) {
            fac[cnt++] = sh_nth_prime(d);
        }
        /* next prime */
        uint64_t c = pk + 1;
        for (;; c++) {
            bool ok = true;
            for (uint64_t q = 2; q * q <= c; q++) {
                if (c % q == 0) { ok = false; break; }
            }
            if (ok) break;
        }
        pk = c;
    }
    (void)base;
    if (cnt == 0) return (seq_t)0;

    seq_t m = 1;
    for (int i = 0; i < cnt; i++) m *= (seq_t)fac[i];
    seq_t res = 0;
    for (int i = 0; i < cnt; i++) res += m / (seq_t)fac[i];
    return res;
}
