/*
 * A395058  a(n) = A328478(A276085(n)).
 * https://oeis.org/A395058
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn, easy, look
 * Formula:   a(n) = A328478(A276085(n)), where A276085(n) = Sum_{p^e || n}
 *            e*(p-1)#. The code builds A276085(n) exactly as a multi-limb
 *            integer. It then removes the primorial part: for consecutive
 *            primes q_1, q_2, ... it divides by q_j^m_j, where m_j =
 *            min(v_{q_1}, ..., v_{q_j}), and stops at the first prime...
 * Range:     u8 n <= 25, u16 n <= 37, u32 n <= 61, u64 n <= 117,
 *            u128 n <= 213, big any n
 * Validated: full, pass, 4740 terms through n = 4741 (2026-11-26)
 * Helpers:   build_primes_upto, factor_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/build_primes_upto.h"
#include "../utils/factor_u64.h"

static void A395058_mul_small(uint32_t *d, size_t *len, uint32_t m)
{
    uint64_t carry = 0;
    for (size_t i = 0; i < *len; ++i) {
        uint64_t t = (uint64_t)d[i] * m + carry;
        d[i] = (uint32_t)t;
        carry = t >> 32;
    }
    if (carry) d[(*len)++] = (uint32_t)carry;
}

static void A395058_add_mul(uint32_t *dst, size_t *dlen, const uint32_t *src,
                            size_t slen, uint64_t e)
{
    uint64_t carry = 0;
    size_t i = 0;
    size_t top = (slen > *dlen) ? slen : *dlen;
    for (i = 0; i < top; ++i) {
        uint64_t dv = (i < *dlen) ? dst[i] : 0;
        uint64_t sv = (i < slen) ? src[i] : 0;
        uint64_t t = dv + sv * e + carry;   /* e is small, no overflow */
        dst[i] = (uint32_t)t;
        carry = t >> 32;
    }
    while (carry) {
        dst[i++] = (uint32_t)carry;
        carry >>= 32;
    }
    *dlen = i;
    while (*dlen > 0 && dst[*dlen - 1] == 0) --(*dlen);
}

/* out = src / q, returns remainder; out may equal src */
static uint32_t A395058_divmod(const uint32_t *src, size_t len, uint32_t q,
                               uint32_t *out, size_t *olen)
{
    uint64_t rem = 0;
    for (size_t i = len; i-- > 0;) {
        uint64_t cur = (rem << 32) | src[i];
        out[i] = (uint32_t)(cur / q);
        rem = cur % q;
    }
    *olen = len;
    while (*olen > 0 && out[*olen - 1] == 0) --(*olen);
    return (uint32_t)rem;
}

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)1;
    uint64_t u = (uint64_t)n;
    uint64_t facs[64];
    uint64_t exps[64];
    size_t fcnt = 0;
    factor_u64(u, facs, exps, &fcnt);

    uint64_t max_p = 0;
    for (size_t i = 0; i < fcnt; ++i)
        if (facs[i] > max_p) max_p = facs[i];

    uint64_t *primes = NULL;
    size_t pc = 0;
    build_primes_upto((idx_t)(2 * u + 100), &primes, &pc);

    size_t cap = pc + 16;
    uint32_t *P = (uint32_t *)malloc(cap * sizeof(uint32_t));
    uint32_t *X = (uint32_t *)malloc(cap * sizeof(uint32_t));
    uint32_t *T = (uint32_t *)malloc(cap * sizeof(uint32_t));
    for (size_t i = 0; i < cap; ++i) { P[i] = 0; X[i] = 0; T[i] = 0; }
    size_t plen = 1, xlen = 0, tlen = 0;
    P[0] = 1;

    /* X = A276085(n) */
    for (size_t j = 0; j < pc && primes[j] <= max_p; ++j) {
        for (size_t i = 0; i < fcnt; ++i)
            if (facs[i] == primes[j])
                A395058_add_mul(X, &xlen, P, plen, exps[i]);
        A395058_mul_small(P, &plen, (uint32_t)primes[j]);
    }

    /* Remove the primorial part: divide by q_j^min(v_{q_1..q_j}) */
    uint64_t m = UINT64_MAX;
    for (size_t j = 0; j < pc && xlen > 0; ++j) {
        uint32_t q = (uint32_t)primes[j];
        uint64_t c = 0;
        while (c < m) {
            uint32_t r = A395058_divmod(X, xlen, q, T, &tlen);
            if (r != 0) break;
            for (size_t i = 0; i < tlen; ++i) X[i] = T[i];
            for (size_t i = tlen; i < xlen; ++i) X[i] = 0;
            xlen = tlen;
            ++c;
        }
        if (c == 0) break;
        m = c;
    }

    seq_t res = 0;
    for (size_t i = xlen; i-- > 0;) {
        uint32_t limb = X[i];
        for (int s = 24; s >= 0; s -= 8) {
            res = (seq_t)(res << 8);
            res += (seq_t)((limb >> s) & 255u);
        }
    }

    free(P);
    free(X);
    free(T);
    free(primes);
    return res;
}
