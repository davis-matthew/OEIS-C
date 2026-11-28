/*
 * A345930  a(n) = A344756(A276086(n)).
 * https://oeis.org/A345930
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, look
 * Formula:   a(n) = A344756(A276086(n)); with m = A276086(n) = Prod p_i^e_i
 *            (e_i = primorial-base digits of n), a(n) = D/gcd(D,S), D = Sum
 *            e_i*m/p_i (arithmetic derivative), S = Sum m/p_i (A069359); exact bignums
 * Range:     u8 n <= 40, u16 n <= 2578, u32 n <= 13860, u64 n <= 13860,
 *            u128 n <= 13860, big any n
 * Validated: full, pass, 13860 terms through n = 13860 (2026-11-26)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/bignum.h"

seq_t a(idx_t n)
{
    static const unsigned pr[20] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71};
    unsigned dig[20];
    int cnt = 0;
    idx_t rem = n;
    while (rem > 0 && cnt < 20) {
        dig[cnt] = (unsigned)(rem % pr[cnt]);
        rem /= pr[cnt];
        cnt++;
    }
    bn D = {0}, S = {0}, q = {0}, G = {0}, Q = {0};
    for (int i = 0; i < cnt; i++) {
        if (dig[i] == 0) continue;
        bn_set_u64(&q, 1);                            /* q = m / p_i */
        for (int j = 0; j < cnt; j++)
            for (unsigned e = 0; e < dig[j] - (j == i); e++) bn_mul_u32(&q, pr[j]);
        bn_add(&S, &S, &q);
        bn_mul_u32(&q, dig[i]);
        bn_add(&D, &D, &q);
    }
    seq_t res = 0;
    if (!bn_is_zero(&S)) {
        bn_gcd(&G, &D, &S);
        bn_divmod(&Q, NULL, &D, &G);
        res = bn_to_seq(&Q);
    }
    bn_free(&D); bn_free(&S); bn_free(&q); bn_free(&G); bn_free(&Q);
    return res;
}
