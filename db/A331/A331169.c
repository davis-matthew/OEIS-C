/*
 * A331169  If A122111(n) < n, then a(n) = 1, otherwise a(n) = 0.
 * https://oeis.org/A331169
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [A122111(n) < n]; A122111(n) is computed by conjugating
 *            the partition of prime indices of n (with an early exit once the
 *            product exceeds n)
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   factor_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/factor_u64.h"

static uint32_t *A331169_pi = NULL;   /* A331169_pi[k] = pi(k) for k <= A331169_lim */
static uint64_t A331169_lim = 0;

static void A331169_ensure_pi(uint64_t lim)
{
    if (lim <= A331169_lim && A331169_pi) return;
    uint64_t L = A331169_lim ? A331169_lim : 1024;
    while (L < lim) L *= 2;
    unsigned char *comp = (unsigned char *)calloc((size_t)L + 1, 1);
    uint32_t *pi = (uint32_t *)malloc(((size_t)L + 1) * sizeof(uint32_t));
    if (!comp || !pi) abort();
    for (uint64_t i = 2; i * i <= L; ++i)
        if (!comp[i])
            for (uint64_t j = i * i; j <= L; j += i) comp[j] = 1;
    uint32_t c = 0;
    pi[0] = 0;
    if (L >= 1) pi[1] = 0;
    for (uint64_t i = 2; i <= L; ++i) {
        if (!comp[i]) ++c;
        pi[i] = c;
    }
    free(comp);
    free(A331169_pi);
    A331169_pi = pi;
    A331169_lim = L;
}

/* k-th prime for small k (k <= 128) */
static uint64_t A331169_small_prime(uint64_t k)
{
    static uint64_t pr[130];
    static size_t cnt = 0;
    if (cnt == 0) {
        uint64_t c = 2;
        while (cnt < 130) {
            bool ok = true;
            for (size_t i = 0; i < cnt && pr[i] * pr[i] <= c; ++i)
                if (c % pr[i] == 0) { ok = false; break; }
            if (ok) pr[cnt++] = c;
            ++c;
        }
    }
    return pr[k - 1];
}

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)0;

    uint64_t N = (uint64_t)n;
    A331169_ensure_pi(N);

    uint64_t primes[64];
    uint64_t exps[64];
    size_t pcnt = 0;
    factor_u64(N, primes, exps, &pcnt);

    uint64_t indices[128];
    size_t cnt = 0;
    for (size_t i = 0; i < pcnt; ++i) {
        uint64_t idx = (uint64_t)A331169_pi[primes[i]];
        for (uint64_t e = 0; e < exps[i] && cnt < 128; ++e)
            indices[cnt++] = idx;
    }

    for (size_t i = 1; i < cnt; ++i) {
        uint64_t v = indices[i];
        size_t j = i;
        while (j > 0 && indices[j - 1] > v) {
            indices[j] = indices[j - 1];
            --j;
        }
        indices[j] = v;
    }

    uint64_t result = 1;
    uint64_t remaining = cnt;
    uint64_t last_part = 1;
    size_t pos = 0;
    while (pos < cnt) {
        uint64_t current = indices[pos];
        uint64_t freq = 0;
        while (pos < cnt && indices[pos] == current) {
            ++freq;
            ++pos;
        }
        uint64_t length = current - last_part + 1;
        uint64_t pv = A331169_small_prime(remaining);
        for (uint64_t l = 0; l < length; ++l) {
            if (result > N / pv) return (seq_t)0; /* A122111(n) > n */
            result *= pv;
        }
        remaining -= freq;
        last_part = current + 1;
    }
    return (seq_t)(result < N ? 1 : 0);
}
