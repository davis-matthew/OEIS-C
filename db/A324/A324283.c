/*
 * A324283  Multiplicative with a(p^e) = A276086(p^e).
 * https://oeis.org/A324283
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, mult
 * Formula:   a(n) = Product_{p^e || n} A276086(p^e), where A276086(m) =
 *            Product_k prime(k+1)^d_k and d_k are the primorial-base digits
 *            of m; a(1) = 1
 * Range:     u8 n <= 16, u16 n <= 58, u32 n <= 418, u64 n <= 2308,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static const uint64_t PR_SMALL[20] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71};

static seq_t A276086_val(uint64_t m)
{
    uint64_t prim[20];
    int maxk = 0;
    prim[0] = 1;
    for (int k = 1; k < 20; ++k) {
        if (prim[k-1] > UINT64_MAX / PR_SMALL[k-1]) break;
        prim[k] = prim[k-1] * PR_SMALL[k-1];
        if (prim[k] > m) break;
        maxk = k;
    }
    seq_t result = 1;
    uint64_t rem = m;
    for (int k = maxk; k >= 0; --k) {
        uint64_t digit = rem / prim[k];
        rem -= digit * prim[k];
        for (uint64_t i = 0; i < digit; ++i)
            result *= (seq_t)PR_SMALL[k];
    }
    return result;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    seq_t result = 1;
    for (uint64_t d = 2; d * d <= m; ++d) {
        if (m % d == 0) {
            uint64_t pe = 1;
            while (m % d == 0) { m /= d; pe *= d; }
            result *= A276086_val(pe);
        }
    }
    if (m > 1) result *= A276086_val(m);
    return result;
}
