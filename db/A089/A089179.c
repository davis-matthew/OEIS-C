/*
 * A089179  Number of equivalence classes of permutations of n letters, where
 *          the relation is that f and g are equivalent if every cycle of f is
 *          a power of some cycle of g.
 * https://oeis.org/A089179
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = n*A003510(n-1) for n>=1, a(0)=1; A003510 has e.g.f.
 *            exp(Sum_{j>=1} x^j/(j*phi(j)))
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 13, u64 n <= 21, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 23 (2026-11-21)
 * Helpers:   mem, totient_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/totient_u64.h"
#include "../utils/mem.h"

static seq_t A003510_a(idx_t n) {
    if (n == 0) return 1;

    seq_t *a_vals = mem_new(seq_t, n + 1);
    a_vals[0] = 1;

    for (idx_t i = 1; i <= n; i++) {
        seq_t sum = 0;
        seq_t falling = 1;

        for (idx_t j = 1; j <= i; j++) {
            uint64_t phi_j = totient_u64(j);
            sum += (falling / (seq_t)phi_j) * a_vals[i - j];
            if (j < i)
                falling *= (seq_t)(i - j);
        }

        a_vals[i] = sum;
    }

    seq_t result = a_vals[n];
    mem_free(a_vals);
    return result;
}

seq_t a(idx_t n) {
    if (n == 0) return 1;
    return (seq_t)n * A003510_a(n - 1);
}
