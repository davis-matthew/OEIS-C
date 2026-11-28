/*
 * A328382  a(n) = A276086(n) mod A003415(n), where A276086 is the primorial
 *          base exp-function and A003415 is the arithmetic derivative.
 * https://oeis.org/A328382
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A276086(n) mod A003415(n); A276086(n) = Prod_k
 *            prime(k+1)^d_k(n), where d_k(n) are the primorial-base digits of
 *            n, evaluated modulo A003415(n)
 * Range:     u8 n <= 143, u16 n <= 15871, u32 n <= 30030, u64 n <= 30030,
 *            u128 n <= 30030, big any n
 * Validated: full, pass, 30029 terms through n = 30030 (2026-11-26)
 * Helpers:   mulmod
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mulmod.h"

static uint64_t A328382_nextprime(uint64_t p)
{
    uint64_t c = p + 1;
    for (;; ++c) {
        bool ok = true;
        for (uint64_t d = 2; d * d <= c; ++d) {
            if (c % d == 0) { ok = false; break; }
        }
        if (ok && c >= 2) return c;
    }
}

seq_t a(idx_t n)
{
    /* A003415(n): arithmetic derivative, as a native 64-bit value */
    uint64_t der = 0;
    if (n > 1) {
        uint64_t rem = (uint64_t)n;
        for (uint64_t p = 2; p * p <= rem; ++p) {
            uint64_t e = 0;
            while (rem % p == 0) { rem /= p; ++e; }
            if (e > 0) der += ((uint64_t)n / p) * e;
        }
        if (rem > 1) der += (uint64_t)n / rem;
    }
    if (der == 0) return (seq_t)0; /* only for n < 2, below offset */

    /* A276086(n) mod der */
    uint64_t ex = 1 % der;
    {
        uint64_t rem = (uint64_t)n;
        uint64_t p = 2;
        while (rem > 0) {
            uint64_t d = rem % p;
            rem /= p;
            uint64_t pm = p % der;
            for (uint64_t i = 0; i < d; ++i) ex = mulmod(ex, pm, der);
            p = A328382_nextprime(p);
        }
    }

    return (seq_t)ex;
}
