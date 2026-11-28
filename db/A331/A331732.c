/*
 * A331732  Odd part of A241909(n).
 * https://oeis.org/A331732
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000265(A241909(n)); if n = p_{i1}*p_{i2}*...*p_{ik} with
 *            i1 <= i2 <= ... <= ik, then a(n) = 3^(i2-i1) * 5^(i3-i2) * ... *
 *            prime(k)^(1 + ik - i_{k-1}), and a(n) = 1 when k <= 1
 * Range:     u8 n <= 25, u16 n <= 61, u32 n <= 145, u64 n <= 357,
 *            u128 n <= 837, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   ipow_idx
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/ipow_idx.h"

static uint32_t *A331732_pi = NULL;    /* pi(x) for 0 <= x <= lim */
static uint32_t *A331732_pl = NULL;    /* list of primes <= lim */
static size_t A331732_pcnt = 0;
static size_t A331732_lim = 0;

static void A331732_ensure(size_t L)
{
    if (L <= A331732_lim) return;
    size_t nl = A331732_lim * 2;
    if (nl < L) nl = L;
    if (nl < 1024) nl = 1024;
    unsigned char *comp = (unsigned char *)calloc(nl + 1, 1);
    uint32_t *pi = (uint32_t *)malloc((nl + 1) * sizeof(uint32_t));
    uint32_t *pl = (uint32_t *)malloc((nl / 2 + 2) * sizeof(uint32_t));
    if (!comp || !pi || !pl) abort();
    size_t cnt = 0;
    pi[0] = 0;
    if (nl >= 1) pi[1] = 0;
    for (size_t i = 2; i <= nl; ++i) {
        if (!comp[i]) {
            pl[cnt++] = (uint32_t)i;
            if ((uint64_t)i * i <= (uint64_t)nl)
                for (size_t j = i * i; j <= nl; j += i) comp[j] = 1;
        }
        pi[i] = (uint32_t)cnt;
    }
    free(comp);
    free(A331732_pi);
    free(A331732_pl);
    A331732_pi = pi;
    A331732_pl = pl;
    A331732_pcnt = cnt;
    A331732_lim = nl;
}

seq_t a(idx_t n)
{
    if (n <= (idx_t)3) return (seq_t)1;
    A331732_ensure((size_t)n);

    idx_t indices[128];
    size_t total = 0;
    uint64_t m = (uint64_t)n;
    for (size_t i = 0; i < A331732_pcnt; ++i) {
        uint64_t p = A331732_pl[i];
        if (p * p > m) break;
        while (m % p == 0) {
            indices[total++] = (idx_t)(i + 1);
            m /= p;
        }
    }
    if (m > 1) indices[total++] = (idx_t)A331732_pi[(size_t)m];

    if (total <= 1) return (seq_t)1;

    seq_t result = (seq_t)1;
    for (size_t j = 1; j < total; ++j) {
        idx_t e = indices[j] - indices[j - 1];
        if (j == total - 1) e += 1;
        if (e == 0) continue;
        seq_t base = (seq_t)A331732_pl[j];   /* (j+1)-th prime */
        result = result * ipow_idx(base, e);
    }
    return result;
}
