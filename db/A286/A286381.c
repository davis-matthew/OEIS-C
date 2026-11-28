/*
 * A286381  Compound filter: a(n) = P(A055881(n), A278236(n)), where P(n,k) is
 *          sequence A000027 used as a pairing function.
 * https://oeis.org/A286381
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (2 + (A055881(n)+A278236(n))^2 - A055881(n) -
 *            3*A278236(n))/2
 * Range:     u8 n <= 8, u16 n <= 34, u32 n <= 190, u64 n <= 2038,
 *            u128 n <= 10080, big any n
 * Validated: full, pass, 10080 terms through n = 10080 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

static seq_t A055881_a(idx_t n)
{
    idx_t factorial = 1;
    seq_t result = 0;
    idx_t m = 1;
    while (1) {
        if (factorial > n / m) break;
        factorial *= m;
        if (n % factorial == 0) {
            result = (seq_t)m;
        } else {
            break;
        }
        ++m;
    }
    return result;
}

#include <stdlib.h>
#include "../utils/bignum.h"

static const unsigned A278236_p[] = {
    2, 3, 5, 7, 11, 13, 17, 19, 23, 29,
    31, 37, 41, 43, 47, 53, 59, 61, 67, 71
};

/* A278236(n) into y, exact (multi-limb) */
static void A278236_a(idx_t n, bn *y)
{
    uint8_t exps[24];
    size_t cnt = 0;
    idx_t m = n;
    size_t pos = 0;
    while (m > 0) {
        uint64_t digit = m % (pos + 2);
        if (digit != 0) {
            exps[cnt++] = (uint8_t)digit;
        }
        m /= (pos + 2);
        pos++;
    }
    for (size_t i = 0; i < cnt; ++i)
        for (size_t j = i + 1; j < cnt; ++j)
            if (exps[i] < exps[j]) {
                uint8_t t = exps[i];
                exps[i] = exps[j];
                exps[j] = t;
            }
    bn_set_u64(y, 1);
    for (size_t i = 0; i < cnt; ++i)
        for (uint8_t k = 0; k < exps[i]; ++k)
            bn_mul_u32(y, A278236_p[i]);
}

seq_t a(idx_t n)
{
    /* P(x, y) = (2 + (x+y)^2 - x - 3y)/2, formed exactly so the halving is exact */
    uint64_t x = (uint64_t)A055881_a(n);
    bn y = {0}, s = {0}, t = {0};
    A278236_a(n, &y);
    bn_copy(&s, &y); bn_add_u64(&s, x);
    bn_mul(&s, &s, &s);
    bn_add_u64(&s, 2);
    bn_sub_u64(&s, x);
    bn_copy(&t, &y); bn_mul_u32(&t, 3); bn_sub(&s, &s, &t);
    bn_shr(&s, 1);
    seq_t v = bn_to_seq(&s);
    bn_free(&y); bn_free(&s); bn_free(&t);
    return v;
}
