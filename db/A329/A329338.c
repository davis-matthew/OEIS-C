/*
 * A329338  a(n) = {1{0}^(A268336(n)-1)}^(n-1){1}{0}^A051903(n): upper bound
 *          for A329126(n).
 * https://oeis.org/A329338
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A007088(2^e*(m^n-1)/(m-1)), m = 2^k, k = A268336(n), e =
 *            A051903(n); i.e. a(n) = Sum_{i=0..n-1} 10^(e+k*i)
 * Range:     u8 n <= 2, u16 n <= 2, u32 n <= 4, u64 n <= 6, u128 n <= 10,
 *            big any n
 * Validated: partial, pass, 11 terms through n = 11 (2026-11-21)
 * Helpers:   factor_u64, gcd, ipow_idx
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/factor_u64.h"
#include "../utils/gcd.h"
#include "../utils/ipow_idx.h"

static seq_t A329338_lambda(idx_t n)
{
    if (n <= (idx_t)1) return (seq_t)1;
    uint64_t pr[64], ex[64];
    size_t cnt = 0;
    factor_u64((uint64_t)n, pr, ex, &cnt);
    seq_t lam = (seq_t)1;
    for (size_t i = 0; i < cnt; ++i) {
        uint64_t p = pr[i];
        idx_t e = (idx_t)ex[i];
        seq_t term;
        if (p == 2ULL) {
            if (e == 1) term = (seq_t)1;
            else if (e == 2) term = (seq_t)2;
            else term = ipow_idx((seq_t)2, e - 2);
        } else {
            term = ipow_idx((seq_t)p, e - 1) * (seq_t)(p - 1);
        }
        seq_t g = gcd(lam, term);
        lam = (lam / g) * term;
    }
    return lam;
}

seq_t a(idx_t n)
{
    seq_t lam = A329338_lambda(n);
    seq_t g = gcd(lam, (seq_t)n);
    unsigned long long k = (unsigned long long)(lam / g);

    unsigned long long e = 0;
    if (n > (idx_t)1) {
        uint64_t pr[64], ex[64];
        size_t cnt = 0;
        factor_u64((uint64_t)n, pr, ex, &cnt);
        for (size_t i = 0; i < cnt; ++i)
            if (ex[i] > e) e = ex[i];
    }

    seq_t pk = 1;
    for (unsigned long long i = 0; i < k; ++i) pk *= 10;

    seq_t r = 0;
    for (idx_t i = 0; i < n; ++i) r = r * pk + 1;

    for (unsigned long long i = 0; i < e; ++i) r *= 10;
    return r;
}
