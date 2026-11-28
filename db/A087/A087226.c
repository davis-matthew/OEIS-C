/*
 * A087226  LCM of terms in Collatz (3x+1) function initiated at n.
 * https://oeis.org/A087226
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = lcm of the Collatz trajectory of n = Prod p^(max v_p over the terms)
 * Range:     u8 n <= 6, u16 n <= 6, u32 n <= 26, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

/* the exponents are collected per prime and the product taken in seq_t
   (exact mod 2^w in fixed widths) */
seq_t a(idx_t n)
{
    uint64_t pr[512], ex[512];
    int c = 0;
    for (uint64_t x = (uint64_t)n;; x = (x & 1) ? 3 * x + 1 : x / 2) {
        uint64_t m = x;
        for (uint64_t p = 2; m > 1; p++) {
            if (p * p > m) p = m;
            if (m % p) continue;
            uint64_t e = 0;
            while (m % p == 0) { m /= p; e++; }
            int i = 0;
            while (i < c && pr[i] != p) i++;
            if (i == c) { pr[c] = p; ex[c] = 0; c++; }
            if (e > ex[i]) ex[i] = e;
        }
        if (x == 1) break;
    }
    seq_t r = 1;
    for (int i = 0; i < c; i++) for (uint64_t k = 0; k < ex[i]; k++) r *= (seq_t)pr[i];
    return r;
}
