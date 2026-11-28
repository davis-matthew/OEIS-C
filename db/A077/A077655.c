/*
 * A077655  Number of consecutive successors of n having the same number of
 *          prime factors as n (counted with multiplicity).
 * https://oeis.org/A077655
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = max{k ≥ 0 | Ω(n+i) = Ω(n) for all 1 ≤ i ≤ k} * where Ω(n)
 *            is the number of prime factors of n counted with multiplicity *
 *            (Ω(1) = 0). This function computes a(n) by testing consecutive *
 *            integers n+1, n+2, … until the Ω value differs, counting how
 *            many * successive integers share the same...
 * Range:     u8 n <= 100000, u16 n <= 100000, u32 n <= 100000,
 *            u64 n <= 100000, u128 n <= 100000, big any n
 * Validated: full, pass, 100000 terms through n = 100000 (2026-11-20)
 * Helpers:   bigomega
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>   /* for standard integer types */
#include "../utils/bigomega.h"

seq_t a(idx_t n)
{
    seq_t omega_n = bigomega(n);
    for (idx_t k = 1; ; ++k)
    {
        if (bigomega(n + k) != omega_n)
            return (seq_t)(k - 1);
    }
}
