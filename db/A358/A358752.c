/*
 * A358752  a(n) = 1 if A349905(n) == 2 (mod 4), otherwise 0. Here A349905(n)
 *          is the arithmetic derivative applied to the prime shifted n.
 * https://oeis.org/A358752
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 1 if A349905(n) == 2 (mod 4), else 0; A349905(n) =
 *            A003415(A003961(n)), computed mod 4 from the factorization of n
 * Range:     u8 n <= 100000, u16 n <= 100000, u32 n <= 100000,
 *            u64 n <= 100000, u128 n <= 100000, big any n
 * Validated: full, pass, 100000 terms through n = 100000 (2026-11-26)
 * Helpers:   next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/next_prime.h"

static uint64_t A358752_pow4(uint64_t b, uint64_t e)
{
    uint64_t r = 1;
    b &= 3;
    while (e--) {
        r = (r * b) & 3;
        if (r == 0) break;
    }
    return r;
}

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)0;

    uint64_t qm[64];
    uint64_t ex[64];
    int cnt = 0;
    uint64_t m = (uint64_t)n;

    for (uint64_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            uint64_t e = 0;
            while (m % p == 0) { m /= p; e++; }
            qm[cnt] = next_prime(p) & 3;
            ex[cnt] = e;
            cnt++;
        }
    }
    if (m > 1) {
        qm[cnt] = next_prime(m) & 3;
        ex[cnt] = 1;
        cnt++;
    }

    uint64_t d = 0;
    for (int i = 0; i < cnt; i++) {
        uint64_t t = ex[i] & 3;
        t = (t * A358752_pow4(qm[i], ex[i] - 1)) & 3;
        for (int j = 0; j < cnt; j++) {
            if (j != i) t = (t * A358752_pow4(qm[j], ex[j])) & 3;
        }
        d = (d + t) & 3;
    }
    return (seq_t)(d == 2 ? 1 : 0);
}
