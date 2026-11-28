/*
 * A336316  The number of non-unitary divisors in the conjugated prime
 *          factorization of n: a(n) = A048105(A122111(n)).
 * https://oeis.org/A336316
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000005(A122111(n)) - 2^A001221(n); with prime indices of
 *            n sorted descending s_1>=...>=s_L (L=bigomega(n)), s_{L+1}=0,
 *            A000005(A122111(n)) = Product_{k=1..L} (s_k - s_{k+1} + 1)
 * Range:     u8 n <= 1370, u16 n <= 12000, u32 n <= 12000, u64 n <= 12000,
 *            u128 n <= 12000, big any n
 * Validated: full, pass, 12000 terms through n = 12000 (2026-11-26)
 * Helpers:   factor_u64, prime_pi
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/factor_u64.h"
#include "../utils/prime_pi.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;

    uint64_t pr[64];
    uint64_t ex[64];
    size_t pcnt = 0;
    factor_u64((uint64_t)n, pr, ex, &pcnt);

    idx_t s[160];
    size_t L = 0;
    for (size_t i = 0; i < pcnt; ++i) {
        idx_t id = (idx_t)prime_pi((idx_t)pr[i]);
        for (uint64_t e = 0; e < ex[i]; ++e)
            s[L++] = id;
    }

    /* insertion sort, descending */
    for (size_t i = 1; i < L; ++i) {
        idx_t v = s[i];
        size_t j = i;
        while (j > 0 && s[j - 1] < v) {
            s[j] = s[j - 1];
            --j;
        }
        s[j] = v;
    }

    seq_t d = 1;
    for (size_t k = 0; k < L; ++k) {
        idx_t next = (k + 1 < L) ? s[k + 1] : 0;
        d *= (seq_t)(s[k] - next + 1);
    }

    seq_t p2 = 1;
    for (size_t i = 0; i < pcnt; ++i)
        p2 *= 2;

    return d - p2;
}
