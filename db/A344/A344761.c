/*
 * A344761  "Twisted variant" of A342002: a(n) = A342001(A328624(n)) =
 *          A342002(A328625(n)).
 * https://oeis.org/A344761
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = A342001(A328624(n)); with e_0 = d_0, e_k =
 *            d_k*(1+d_{k-1}) mod prime(k+1) from the primorial-base digits
 *            d_k of n, a(n) = rad(m) * Sum_k e_k/p_k where m = Product
 *            p_k^e_k
 * Range:     u8 n <= 38, u16 n <= 2558, u32 n <= 11550, u64 n <= 11550,
 *            u128 n <= 11550, big any n
 * Validated: full, pass, 11551 terms through n = 11550 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

static const uint32_t A344761_pr[25] = {
    2, 3, 5, 7, 11, 13, 17, 19, 23, 29,
    31, 37, 41, 43, 47, 53, 59, 61, 67, 71,
    73, 79, 83, 89, 97
};

seq_t a(idx_t n)
{
    uint64_t d[25];
    uint64_t e[25];
    size_t len = 0;
    uint64_t v = (uint64_t)n;
    while (v != 0 && len < 25) {
        d[len] = v % A344761_pr[len];
        v /= A344761_pr[len];
        ++len;
    }
    seq_t rad = 1;
    for (size_t k = 0; k < len; ++k) {
        e[k] = (k == 0) ? d[0] : (d[k] * (d[k - 1] + 1)) % A344761_pr[k];
        if (e[k] > 0) rad *= (seq_t)A344761_pr[k];
    }
    seq_t result = 0;
    for (size_t k = 0; k < len; ++k) {
        if (e[k] > 0)
            result += (rad / (seq_t)A344761_pr[k]) * (seq_t)e[k];
    }
    return result;
}
