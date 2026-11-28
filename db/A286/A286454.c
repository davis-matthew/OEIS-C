/*
 * A286454  Compound filter (prime signature & prime signature of conjugated
 *          prime factorization): a(n) = P(A101296(n), A286621(n)), where
 *          P(n,k) is sequence A000027 used as a pairing function.
 * https://oeis.org/A286454
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (2 + (x+y)^2 - x - 3*y)/2 with x = A101296(n), y =
 *            A286621(n) (Cantor pairing, A000027)
 * Range:     u8 n <= 29, u16 n <= 669, u32 n <= 10000, u64 n <= 10000,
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
#include <string.h>

/* ---------------- A101296 ---------------- */
static void A101296_extract_signature(idx_t n, uint8_t *exps, uint8_t *len_out) {
    uint8_t len = 0;
    uint64_t x  = n;
    uint8_t cnt = 0;
    while ((x & 1ULL) == 0) { cnt++; x >>= 1; }
    if (cnt) exps[len++] = cnt;
    uint64_t p = 3;
    while (p * p <= x) {
        cnt = 0;
        while (x % p == 0) { cnt++; x /= p; }
        if (cnt) exps[len++] = cnt;
        p += 2;
    }
    if (x > 1) exps[len++] = 1;
    for (uint8_t i = 1; i < len; ++i) {
        uint8_t key = exps[i];
        uint8_t j = i;
        while (j > 0 && exps[j-1] > key) { exps[j] = exps[j-1]; --j; }
        exps[j] = key;
    }
    *len_out = len;
}

static const uint64_t A101296_small_primes[] = {
    2ULL,3ULL,5ULL,7ULL,11ULL,13ULL,17ULL,19ULL,23ULL,29ULL,
    31ULL,37ULL,41ULL,43ULL,47ULL,53ULL,59ULL,61ULL,67ULL,71ULL
};

typedef struct {
    uint8_t  len;
    uint8_t  exps[16];
    uint16_t rank;
} A101296_sig_entry_t;

static A101296_sig_entry_t *A101296_sig_table = NULL;
static size_t A101296_sig_count = 0;
static size_t A101296_sig_cap = 0;
static uint16_t *A101296_least_rank = NULL;
static size_t A101296_least_cap = 0;
static idx_t A101296_global_max = 0;

static void A101296_grow_sig_table(void) {
    size_t new_cap = (A101296_sig_cap == 0) ? 16 : A101296_sig_cap * 2;
    A101296_sig_entry_t *t = (A101296_sig_entry_t*)realloc(A101296_sig_table, new_cap * sizeof(A101296_sig_entry_t));
    if (!t) abort();
    A101296_sig_table = t;
    A101296_sig_cap = new_cap;
}

static void A101296_grow_least_rank(size_t need) {
    if (need <= A101296_least_cap) return;
    size_t new_cap = (A101296_least_cap == 0) ? 64 : A101296_least_cap;
    while (new_cap <= need) new_cap <<= 1;
    uint16_t *arr = (uint16_t*)realloc(A101296_least_rank, new_cap * sizeof(uint16_t));
    if (!arr) abort();
    memset(arr + A101296_least_cap, 0, (new_cap - A101296_least_cap) * sizeof(uint16_t));
    A101296_least_rank = arr;
    A101296_least_cap = new_cap;
}

static seq_t A101296_least_from_signature(const uint8_t *exps, uint8_t len) {
    seq_t prod = 1;
    for (uint8_t i = 0; i < len; ++i) {
        seq_t p = (seq_t)A101296_small_primes[len-1-i];
        for (uint8_t e = 0; e < exps[i]; ++e) prod *= p;
    }
    return prod;
}

static void A101296_generate_up_to(idx_t limit) {
    if (limit <= A101296_global_max) return;
    for (idx_t i = A101296_global_max + 1; i <= limit; ++i) {
        uint8_t exps[16], len;
        A101296_extract_signature(i, exps, &len);
        size_t pos = A101296_sig_count;
        for (size_t j = 0; j < A101296_sig_count; ++j) {
            if (A101296_sig_table[j].len != len) continue;
            bool same = true;
            for (uint8_t k = 0; k < len; ++k)
                if (A101296_sig_table[j].exps[k] != exps[k]) { same = false; break; }
            if (same) { pos = j; break; }
        }
        if (pos == A101296_sig_count) {
            if (A101296_sig_count >= A101296_sig_cap) A101296_grow_sig_table();
            A101296_sig_table[A101296_sig_count].len = len;
            memcpy(A101296_sig_table[A101296_sig_count].exps, exps, len);
            A101296_sig_table[A101296_sig_count].rank = (uint16_t)(A101296_sig_count + 1);
            pos = A101296_sig_count;
            ++A101296_sig_count;
            A101296_grow_least_rank((size_t)i + 1);
            A101296_least_rank[i] = A101296_sig_table[pos].rank;
        }
    }
    A101296_global_max = limit;
}

static seq_t A101296_a(idx_t n) {
    uint8_t exps[16], len;
    A101296_extract_signature(n, exps, &len);
    seq_t least = A101296_least_from_signature(exps, len);
    A101296_generate_up_to((idx_t)least);
    return (seq_t)A101296_least_rank[(size_t)least];
}

/* ---------------- A286621 ---------------- */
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

/* ---------------- main ---------------- */
seq_t a(idx_t n)
{
    seq_t x = A101296_a(n);
    seq_t y = A286621_a(n);
    seq_t s = x + y;
    return (s * s + 2 - x - 3 * y) / 2;
}
