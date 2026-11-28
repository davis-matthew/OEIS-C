/*
 * A212844  a(n) = 2^(n+2) mod n.
 * https://oeis.org/A212844
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2^(n+2) mod n
 * Range:     u8 n <= 255, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-20)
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
    /* Guard against a zero index, although the sequence is defined for n >= 1 */
    if (n == 0) return 0;

    /* Compute 2^(n+2) mod n using the provided modular exponentiation routine. */
    return powmod((seq_t)2, (uint64_t)(n + 2), (seq_t)n);
}
