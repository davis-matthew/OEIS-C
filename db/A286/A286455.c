/*
 * A286455  Compound filter (smallest prime dividing n & prime signature of
 *          conjugated prime factorization): a(n) = P(A055396(n), A286621(n)),
 *          where P(n,k) is sequence A000027 used as a pairing function.
 * https://oeis.org/A286455
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (1/2)*(2 + (x+y)^2 - x - 3*y), x = A055396(n), y =
 *            A286621(n)
 * Range:     u8 n <= 22, u16 n <= 502, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

static size_t A055396_prime_limit = 0;
static size_t A055396_prime_count = 0;
static idx_t *A055396_prime_list = NULL;

static void A055396_ensure(idx_t limit)
{
    if ((size_t)limit <= A055396_prime_limit)
        return;
    size_t sieve_size = (size_t)limit + 1;
    unsigned char *sieve = (unsigned char *)malloc(sieve_size);
    if (!sieve) return;
    for (size_t i = 0; i < sieve_size; ++i) sieve[i] = 1;
    sieve[0] = sieve[1] = 0;
    for (size_t i = 2; i * i <= (size_t)limit; ++i)
        if (sieve[i])
            for (size_t j = i * i; j <= (size_t)limit; j += i) sieve[j] = 0;
    size_t cnt = 0;
    for (size_t i = 2; i <= (size_t)limit; ++i) if (sieve[i]) ++cnt;
    idx_t *nl = (idx_t *)malloc(cnt * sizeof(idx_t));
    if (!nl) { free(sieve); return; }
    size_t k = 0;
    for (size_t i = 2; i <= (size_t)limit; ++i) if (sieve[i]) nl[k++] = (idx_t)i;
    free(A055396_prime_list);
    A055396_prime_list = nl;
    A055396_prime_count = cnt;
    A055396_prime_limit = (size_t)limit;
    free(sieve);
}

static seq_t A055396_index_of_prime(idx_t p)
{
    size_t lo = 0, hi = A055396_prime_count;
    while (lo < hi) {
        size_t mid = (lo + hi) >> 1;
        idx_t val = A055396_prime_list[mid];
        if (val < p) lo = mid + 1;
        else if (val > p) hi = mid;
        else return (seq_t)(mid + 1);
    }
    return (seq_t)0;
}

static seq_t A055396_a(idx_t n)
{
    if (n <= 1) return (seq_t)0;
    A055396_ensure(n);
    idx_t spf = n;
    for (size_t i = 0; i < A055396_prime_count; ++i) {
        idx_t p = A055396_prime_list[i];
        if (p * p > n) break;
        if (n % p == 0) { spf = p; break; }
    }
    return A055396_index_of_prime(spf);
}

static uint32_t *A286621_ids = NULL;
static size_t A286621_L = 0;

static void A286621_build(size_t L)
{
    uint32_t *spf = (uint32_t *)calloc(L + 1, sizeof(uint32_t));
    uint32_t *pidx = (uint32_t *)calloc(L + 1, sizeof(uint32_t));
    uint32_t *ids = (uint32_t *)calloc(L + 1, sizeof(uint32_t));
    uint32_t *koff = (uint32_t *)calloc(L + 2, sizeof(uint32_t));
    uint32_t *klen = (uint32_t *)calloc(L + 2, sizeof(uint32_t));
    uint32_t *pool = (uint32_t *)malloc(sizeof(uint32_t) * 16 * (L + 1));
    size_t hs = 1;
    while (hs < 2 * (L + 1)) hs <<= 1;
    uint32_t *ht = (uint32_t *)calloc(hs, sizeof(uint32_t));
    if (!spf || !pidx || !ids || !koff || !klen || !pool || !ht) abort();

    uint32_t pc = 0;
    for (size_t i = 2; i <= L; ++i) {
        if (spf[i] == 0) {
            pidx[i] = ++pc;
            for (size_t j = i; j <= L; j += i)
                if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
    }

    uint32_t nclass = 0;
    size_t poolsz = 0;
    for (size_t n = 1; n <= L; ++n) {
        uint32_t gaps[32];
        uint32_t cnt = 0;
        size_t m = n;
        uint32_t prev = 0;
        while (m > 1) {
            uint32_t p = spf[m];
            while (m % p == 0) m /= p;
            uint32_t ix = pidx[p];
            gaps[cnt++] = ix - prev;
            prev = ix;
        }
        for (uint32_t i = 1; i < cnt; ++i) {
            uint32_t v = gaps[i];
            uint32_t j = i;
            while (j > 0 && gaps[j - 1] > v) { gaps[j] = gaps[j - 1]; --j; }
            gaps[j] = v;
        }
        uint64_t h = 1469598103934665603ULL;
        h ^= cnt; h *= 1099511628211ULL;
        for (uint32_t i = 0; i < cnt; ++i) { h ^= gaps[i]; h *= 1099511628211ULL; }
        size_t pos = (size_t)(h ^ (h >> 29)) & (hs - 1);
        uint32_t found = 0;
        while (ht[pos] != 0) {
            uint32_t c = ht[pos];
            if (klen[c] == cnt) {
                uint32_t eq = 1;
                for (uint32_t i = 0; i < cnt; ++i)
                    if (pool[koff[c] + i] != gaps[i]) { eq = 0; break; }
                if (eq) { found = c; break; }
            }
            pos = (pos + 1) & (hs - 1);
        }
        if (!found) {
            found = ++nclass;
            koff[found] = (uint32_t)poolsz;
            klen[found] = cnt;
            for (uint32_t i = 0; i < cnt; ++i) pool[poolsz++] = gaps[i];
            ht[pos] = found;
        }
        ids[n] = found;
    }

    free(spf); free(pidx); free(koff); free(klen); free(pool); free(ht);
    free(A286621_ids);
    A286621_ids = ids;
    A286621_L = L;
}

static seq_t A286621_a(idx_t n)
{
    if ((size_t)n > A286621_L) {
        size_t L = (size_t)n;
        if (L < 2 * A286621_L) L = 2 * A286621_L;
        if (L < 1024) L = 1024;
        A286621_build(L);
    }
    return (seq_t)A286621_ids[(size_t)n];
}

seq_t a(idx_t n)
{
    seq_t x = A055396_a(n);
    seq_t y = A286621_a(n);
    seq_t s = x + y;
    return (2 + s * s - x - 3 * y) / 2;
}
