/*
 * A395053  a(n) = 1 if the greatest prime dividing A276085(n) is larger than
 *          the greatest prime dividing n, otherwise 0, where A276085 is fully
 *          additive with a(p) = p#/p. a(1) = 0 by convention.
 * https://oeis.org/A395053
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = [n>1 and A395052(n) > A006530(n)], where A395052 =
 *            gpf(A276085(n)); computed with a small bignum by dividing out
 *            all primes <= gpf(n) from A276085(n) and testing whether
 *            anything >1 remains
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

static void bn_mul_small(uint32_t *a, size_t *len, uint32_t m)
{
    uint64_t carry = 0;
    for (size_t i = 0; i < *len; ++i) {
        uint64_t t = (uint64_t)a[i] * m + carry;
        a[i] = (uint32_t)t;
        carry = t >> 32;
    }
    if (carry) a[(*len)++] = (uint32_t)carry;
}

static uint32_t bn_mod_small(const uint32_t *a, size_t len, uint32_t m)
{
    uint64_t r = 0;
    for (size_t i = len; i-- > 0;)
        r = (((r << 32) | a[i]) % m);
    return (uint32_t)r;
}

static void bn_div_small(uint32_t *a, size_t *len, uint32_t m)
{
    uint64_t r = 0;
    for (size_t i = *len; i-- > 0;) {
        uint64_t cur = (r << 32) | a[i];
        a[i] = (uint32_t)(cur / m);
        r = cur % m;
    }
    while (*len > 1 && a[*len - 1] == 0) --(*len);
}

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)0;

    uint64_t m = (uint64_t)n;
    uint64_t fp[64];
    uint32_t fe[64];
    size_t fc = 0;
    for (uint64_t d = 2; d * d <= m; d += (d == 2 ? 1 : 2)) {
        if (m % d == 0) {
            uint32_t e = 0;
            while (m % d == 0) { m /= d; ++e; }
            fp[fc] = d; fe[fc] = e; ++fc;
        }
    }
    if (m > 1) { fp[fc] = m; fe[fc] = 1; ++fc; }
    uint64_t P = fp[fc - 1];

    char *comp = (char *)calloc((size_t)P + 1, 1);
    size_t L = (size_t)(P / 16) + 16;
    uint32_t *sum = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *prod = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *tmp = (uint32_t *)calloc(L, sizeof(uint32_t));
    size_t slen = 1, plen = 1;
    prod[0] = 1;

    size_t fi = 0;
    for (uint64_t k = 2; k <= P; ++k) {
        if (comp[k]) continue;
        for (uint64_t j = k * k; j <= P; j += k) comp[j] = 1;
        if (fi < fc && fp[fi] == k) {
            /* tmp = e * prod ; sum += tmp */
            memcpy(tmp, prod, plen * sizeof(uint32_t));
            size_t tlen = plen;
            bn_mul_small(tmp, &tlen, fe[fi]);
            size_t mx = tlen > slen ? tlen : slen;
            uint64_t carry = 0;
            for (size_t i = 0; i < mx; ++i) {
                uint64_t t = carry;
                if (i < slen) t += sum[i];
                if (i < tlen) t += tmp[i];
                sum[i] = (uint32_t)t;
                carry = t >> 32;
            }
            slen = mx;
            if (carry) sum[slen++] = (uint32_t)carry;
            ++fi;
        }
        if (k < P) bn_mul_small(prod, &plen, (uint32_t)k);
    }

    for (uint64_t k = 2; k <= P; ++k) {
        if (comp[k]) continue;
        while (!(slen == 1 && sum[0] <= 1) && bn_mod_small(sum, slen, (uint32_t)k) == 0)
            bn_div_small(sum, &slen, (uint32_t)k);
    }

    seq_t res = (slen > 1 || sum[0] > 1) ? (seq_t)1 : (seq_t)0;
    free(comp); free(sum); free(prod); free(tmp);
    return res;
}
