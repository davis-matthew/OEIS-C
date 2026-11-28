/*
 * A354868  Parity of Dirichlet inverse of A122111.
 * https://oeis.org/A354868
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000035(A354866(n)), where A354866 is the Dirichlet
 *            inverse of A122111; computed mod 2 via a(1)=1, a(n) = Sum_{d|n,
 *            d<n} (A122111(n/d) mod 2) * a(d) mod 2
 * Range:     u8 n <= 1618, u16 n <= 100000, u32 n <= 100000, u64 n <= 100000,
 *            u128 n <= 100000, big any n
 * Validated: full, pass, 100000 terms through n = 100000 (2026-11-26)
 * Helpers:   factor_u64, ipow_idx, mem, prime_pi
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stddef.h>
#include "../utils/factor_u64.h"
#include "../utils/ipow_idx.h"
#include "../utils/prime_pi.h"
#include "../utils/mem.h"

static uint32_t A122111_get_prime(idx_t k)
{
    static uint32_t *pr = NULL;
    static size_t sz   = 0;
    static size_t cap  = 0;
    static uint32_t cand = 3;

    if (sz == 0) {
        cap = 8;
        pr = (uint32_t *)realloc(pr, cap * sizeof(uint32_t));
        if (!pr) abort();
        sz = 0;
    }
    while (sz < (size_t)k) {
        if (sz == 0) {
            pr[sz++] = 2;
            continue;
        }
        uint32_t p = cand;
        bool ok = true;
        for (size_t i = 0; i < sz; ++i) {
            uint32_t prime = pr[i];
            if ((uint64_t)prime * prime > (uint64_t)p) break;
            if (p % prime == 0) { ok = false; break; }
        }
        if (!ok) {
            cand += 2;
            continue;
        }
        if (sz == cap) {
            cap <<= 1;
            pr = (uint32_t *)realloc(pr, cap * sizeof(uint32_t));
            if (!pr) abort();
        }
        pr[sz++] = p;
        cand = p + 2;
    }
    return pr[(size_t)k - 1];
}

static int A122111_cmp_idx(const void *a, const void *b)
{
    idx_t va = *(const idx_t *)a;
    idx_t vb = *(const idx_t *)b;
    return (va > vb) - (va < vb);
}

static seq_t A122111_a(idx_t n)
{
    if (n == 1) return (seq_t)1;

    uint64_t primes[64];
    uint64_t exps[64];
    size_t pcnt;
    factor_u64(n, primes, exps, &pcnt);

    idx_t indices[128];
    size_t idx_cnt = 0;
    for (size_t i = 0; i < pcnt; ++i) {
        idx_t idx = (idx_t)prime_pi(primes[i]);
        for (uint64_t e = 0; e < exps[i]; ++e) {
            indices[idx_cnt++] = idx;
        }
    }
    if (idx_cnt == 0) return (seq_t)1;

    qsort(indices, idx_cnt, sizeof(idx_t), A122111_cmp_idx);

    seq_t result = (seq_t)1;
    idx_t remaining = (idx_t)idx_cnt;
    idx_t last_part = 1;
    size_t pos = 0;
    while (pos < idx_cnt) {
        idx_t current = indices[pos];
        size_t freq = 0;
        while (pos < idx_cnt && indices[pos] == current) {
            ++freq;
            ++pos;
        }
        idx_t length = current - last_part + 1;
        seq_t prime_val = (seq_t)A122111_get_prime(remaining);
        seq_t term = ipow_idx(prime_val, length);
        result = result * term;
        remaining -= (idx_t)freq;
        last_part = current + 1;
    }
    return result;
}

static int A354868_cmp(const void *a, const void *b)
{
    idx_t va = *(const idx_t *)a;
    idx_t vb = *(const idx_t *)b;
    return (va > vb) - (va < vb);
}

static size_t A354868_find(const idx_t *d, size_t cnt, idx_t v)
{
    size_t lo = 0, hi = cnt;
    while (lo + 1 < hi) {
        size_t mid = (lo + hi) / 2;
        if (d[mid] <= v) lo = mid; else hi = mid;
    }
    return lo;
}

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)1;

    size_t cap = 64, cnt = 0;
    idx_t *div = (idx_t *)malloc(cap * sizeof(idx_t));
    if (!div) abort();
    for (idx_t i = 1; i * i <= n; ++i) {
        if (n % i == 0) {
            if (cnt + 2 > cap) {
                cap *= 2;
                div = (idx_t *)realloc(div, cap * sizeof(idx_t));
                if (!div) abort();
            }
            div[cnt++] = i;
            if (i != n / i) div[cnt++] = n / i;
        }
    }
    qsort(div, cnt, sizeof(idx_t), A354868_cmp);

    unsigned char *Av = (unsigned char *)malloc(cnt);
    unsigned char *val = (unsigned char *)malloc(cnt);
    if (!Av || !val) abort();
    for (size_t i = 0; i < cnt; ++i) {
        seq_t v = A122111_a(div[i]);
        Av[i] = (unsigned char)((long long)(v & 1));
    }

    val[0] = 1;
    for (size_t i = 1; i < cnt; ++i) {
        unsigned s = 0;
        for (size_t j = 0; j < i; ++j) {
            if (div[i] % div[j] == 0) {
                size_t q = A354868_find(div, cnt, div[i] / div[j]);
                s ^= (unsigned)(Av[q] & val[j]);
            }
        }
        val[i] = (unsigned char)(s & 1u);
    }
    seq_t res = (seq_t)val[cnt - 1];
    free(Av);
    free(val);
    free(div);
    return res;
}
