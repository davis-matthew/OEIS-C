/*
 * A093661  Partial sums of A093660.
 * https://oeis.org/A093661
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} A093660(k), where A093660(2^m) = floor(m!*e)
 *            (S(0)=1, S(m) = m*S(m-1)+1) and A093660(2^m+2^j) =
 *            A093660(2^(j+1)) for m>j>=0
 * Range:     u8 n <= 23, u16 n <= 53, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 53 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>

static seq_t A093660_S[140];
static int A093660_init = 0;

static seq_t A093660_a(idx_t n)
{
    if (!A093660_init) {
        A093660_init = 1;
        A093660_S[0] = (seq_t)1;
        for (idx_t k = 1; k < 140; ++k)
            A093660_S[(size_t)k] = (seq_t)k * A093660_S[(size_t)(k - 1)] + (seq_t)1;
    }

    idx_t exps[70];
    idx_t count = 0;
    idx_t pos = 0;
    idx_t tmp = n;
    while (tmp) {
        if (tmp & (idx_t)1)
            exps[count++] = pos;
        tmp >>= 1;
        ++pos;
    }

    while (count > 1) {
        idx_t ia = 0, ib = 1;
        if (exps[ia] > exps[ib]) { idx_t t = ia; ia = ib; ib = t; }
        for (idx_t i = 2; i < count; ++i) {
            if (exps[i] < exps[ia]) {
                ib = ia;
                ia = i;
            } else if (exps[i] < exps[ib]) {
                ib = i;
            }
        }
        exps[ia] = exps[ia] + (idx_t)1;
        exps[ib] = exps[count - 1];
        --count;
    }

    return A093660_S[(size_t)exps[0]];
}

seq_t a(idx_t n)
{
    seq_t sum = 0;
    for (idx_t k = 1; k <= n; ++k)
        sum += A093660_a(k);
    return sum;
}
