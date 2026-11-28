/*
 * A346475  a(n) = A342919(A276086(n)).
 * https://oeis.org/A346475
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, look
 * Formula:   a(n) = A342919(A276086(n)); with m = prod p_i^{d_i} (d_i =
 *            digits of n in primorial base), a(n) = D(m)/gcd(D(m), psi(m)), D
 *            = arithmetic derivative = sum d_i*m/p_i, psi = prod
 *            p_i^(d_i-1)*(p_i+1); exact bignums
 * Range:     u8 n <= 40, u16 n <= 2578, u32 n <= 13860, u64 n <= 13860,
 *            u128 n <= 13860, big any n
 * Validated: full, pass, 13861 terms through n = 13860 (2026-11-26)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/bignum.h"

seq_t a(idx_t n)
{
    static const unsigned pr[20] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71};
    if (n == 0) return (seq_t)0;
    unsigned dig[20];
    int cnt = 0;
    idx_t rem = n;
    while (rem > 0 && cnt < 20) {
        dig[cnt] = (unsigned)(rem % pr[cnt]);
        rem /= pr[cnt];
        cnt++;
    }
    bn D = {0}, psi = {0}, q = {0}, G = {0}, Q = {0};
    bn_set_u64(&psi, 1);
    for (int i = 0; i < cnt; i++) {
        if (dig[i] == 0) continue;
        bn_mul_u32(&psi, pr[i] + 1);
        for (unsigned e = 1; e < dig[i]; e++) bn_mul_u32(&psi, pr[i]);
        bn_set_u64(&q, dig[i]);                       /* d_i * m / p_i */
        for (int j = 0; j < cnt; j++)
            for (unsigned e = 0; e < dig[j] - (j == i); e++) bn_mul_u32(&q, pr[j]);
        bn_add(&D, &D, &q);
    }
    bn_gcd(&G, &D, &psi);
    bn_divmod(&Q, NULL, &D, &G);
    seq_t res = bn_to_seq(&Q);
    bn_free(&D); bn_free(&psi); bn_free(&q); bn_free(&G); bn_free(&Q);
    return res;
}
