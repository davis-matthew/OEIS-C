/*
 * A241687  Numbers k such that A035014(k) begins with a 3.
 * https://oeis.org/A241687
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = k-th number with A035014(k) starting with digit 3; digit
 *            k of A035014(k) is 3 iff bit k-1 of A035014(k-1) is set
 *            (computed by a search on A035014 mod 2^K,
 *            A035014(k)=A035014(k-1)+d*10^(k-1), d in {3,4})
 * Range:     u8 n <= 143, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>

static idx_t *A241687_list = NULL;
static size_t A241687_cnt = 0;
static size_t A241687_K = 0;

static void A241687_build(size_t K)
{
    size_t L = K / 32 + 2;
    uint32_t *a = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *p = (uint32_t *)calloc(L, sizeof(uint32_t));
    idx_t *lst = (idx_t *)malloc(sizeof(idx_t) * (K + 1));
    size_t cnt = 0;
    p[0] = 1;
    for (size_t k = 1; k <= K; k++) {
        size_t b = k - 1;
        uint32_t bit = (a[b >> 5] >> (b & 31)) & 1u;
        uint32_t d = bit ? 3u : 4u;
        if (bit) lst[cnt++] = (idx_t)k;
        /* a += d * p */
        uint64_t carry = 0;
        for (size_t i = 0; i < L; i++) {
            uint64_t t = (uint64_t)a[i] + (uint64_t)d * p[i] + carry;
            a[i] = (uint32_t)t;
            carry = t >> 32;
        }
        /* p *= 10 */
        carry = 0;
        for (size_t i = 0; i < L; i++) {
            uint64_t t = (uint64_t)p[i] * 10u + carry;
            p[i] = (uint32_t)t;
            carry = t >> 32;
        }
    }
    free(a);
    free(p);
    free(A241687_list);
    A241687_list = lst;
    A241687_cnt = cnt;
    A241687_K = K;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    size_t K = A241687_K ? A241687_K : 4096;
    while (A241687_K == 0 || A241687_cnt < (size_t)n) {
        if (A241687_K != 0) K = A241687_K * 2;
        A241687_build(K);
    }
    return (seq_t)A241687_list[n - 1];
}
