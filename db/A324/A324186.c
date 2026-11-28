/*
 * A324186  Sum of odd divisors permuted by A163511: a(n) =
 *          A000593(A163511(n)).
 * https://oeis.org/A324186
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000593(A163511(n)); A163511(n) is factored directly from
 *            the binary expansion of n, and a(n) is the product over odd
 *            primes p^e of (1+p+...+p^e)
 * Range:     u8 n <= 32, u16 n <= 258, u32 n <= 8206, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16385 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    unsigned long pr[64];
    unsigned e[64];
    int cnt = 0, i;
    for (i = 0; i < 64; i++) e[i] = 0;
    for (unsigned long c = 2; cnt < 64; c++) {
        int ok = 1;
        for (unsigned long d = 2; d * d <= c; d++) {
            if (c % d == 0) { ok = 0; break; }
        }
        if (ok) pr[cnt++] = c;
    }
    if (n == 0) return (seq_t)1;

    int r = 0;
    unsigned prev = 0, bitpos = 1;
    idx_t tmp = n;
    while (tmp) {
        if (tmp & 1) {
            e[r] += (unsigned)(bitpos - prev - 1);
            prev = bitpos;
            r++;
        }
        bitpos++;
        tmp >>= 1;
    }
    e[r - 1] += 1; /* extra factor p(r) */

    seq_t result = 1;
    for (i = 1; i < 64; i++) {
        if (e[i] == 0) continue;
        seq_t term = 1, pw = 1;
        for (unsigned j = 0; j < e[i]; j++) {
            pw *= (seq_t)pr[i];
            term += pw;
        }
        result *= term;
    }
    return result;
}
