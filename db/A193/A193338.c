/*
 * A193338  Record values in A001783.
 * https://oeis.org/A193338
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A001783(A193339(n)); A193339 = 1,3,4,5,7,9 then the
 *            primes from 11 on (prime(n-2) for n>=7). For prime p, A001783(p)
 *            = (p-1)!
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 8, u64 n <= 10, u128 n <= 13,
 *            big any n
 * Validated: partial, pass, 14 terms through n = 14 (2026-11-21)
 * Helpers:   gcd_idx
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/gcd_idx.h"

static idx_t A193338_index(idx_t n)
{
    switch (n) {
        case 1: return 1;
        case 2: return 3;
        case 3: return 4;
        case 4: return 5;
        case 5: return 7;
        case 6: return 9;
        default: break;
    }
    idx_t need = n - 2;   /* want need-th prime */
    idx_t count = 0;
    idx_t c = 1;
    while (count < need) {
        c++;
        bool pr = true;
        for (idx_t d = 2; d * d <= c; d++) {
            if (c % d == 0) { pr = false; break; }
        }
        if (pr) count++;
    }
    return c;
}

seq_t a(idx_t n)
{
    idx_t m = A193338_index(n);
    seq_t result = 1;
    for (idx_t k = 1; k < m; k++) {
        if (gcd_idx(k, m) == 1) {
            result *= (seq_t)k;
        }
    }
    return result;
}
