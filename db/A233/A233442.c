/*
 * A233442  a(n) = 2^n mod n^3.
 * https://oeis.org/A233442
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2^n mod n^3
 * Range:     u8 n <= 6, u16 n <= 40, u32 n <= 1625, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-20)
 * Helpers:   powmod
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/powmod.h"

seq_t a(idx_t n)
{
    /* Compute n^3 */
    seq_t nn  = (seq_t)n;
    seq_t mod = nn * nn * nn;

    /* Return 2^n (mod n^3) using the provided modular exponentiation routine */
    return powmod((seq_t)2, n, mod);
}
