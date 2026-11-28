/*
 * A331285  a(n) is the index of the first occurrence of n in A331284.
 * https://oeis.org/A331285
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search. Walk k = 1, 2, 3, ... and count how many times each
 *            value A329605(k) has appeared so far. a(n) is the first k at
 *            which some value reaches a count of n (these are the records of
 *            A331284). Each A329605(k) is a product of powers of small
 *            numbers, so it is stored exactly as its prime-exponent...
 * Range:     u8 n <= 5, u16 n <= 34, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define A331285_MAXN 100000
#define A331285_NP 18

static const uint32_t A331285_sp[A331285_NP] =
    {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61};

static uint32_t *A331285_spf = NULL, *A331285_pidx = NULL;
static uint64_t A331285_S = 0;

static uint32_t *A331285_dv = NULL;   /* distinct exponent vectors */
static uint32_t *A331285_dc = NULL;   /* their counts */
static size_t A331285_dn = 0, A331285_dcap = 0;
static uint32_t *A331285_ht = NULL;   /* index+1 into dv, 0 = empty */
static size_t A331285_hcap = 0;

static uint64_t A331285_K = 0;
static uint32_t A331285_best = 0;
static uint64_t A331285_first[A331285_MAXN + 1];

static void A331285_sieve(uint64_t L)
{
    free(A331285_spf); free(A331285_pidx);
    A331285_spf = (uint32_t *)calloc((size_t)L + 1, sizeof(uint32_t));
    A331285_pidx = (uint32_t *)calloc((size_t)L + 1, sizeof(uint32_t));
    if (!A331285_spf || !A331285_pidx) exit(1);
    uint32_t pc = 0;
    for (uint64_t i = 2; i <= L; i++) {
        if (A331285_spf[i] == 0) {
            A331285_spf[i] = (uint32_t)i;
            A331285_pidx[i] = ++pc;
            if (i * i <= L)
                for (uint64_t j = i * i; j <= L; j += i)
                    if (A331285_spf[j] == 0) A331285_spf[j] = (uint32_t)i;
        }
    }
    A331285_S = L;
}

static uint64_t A331285_hash(const uint32_t *v)
{
    uint64_t h = 1469598103934665603ULL;
    for (int i = 0; i < A331285_NP; i++) {
        h ^= v[i];
        h *= 1099511628211ULL;
        h ^= h >> 29;
    }
    return h;
}

static void A331285_rehash(size_t ncap)
{
    free(A331285_ht);
    A331285_ht = (uint32_t *)calloc(ncap, sizeof(uint32_t));
    if (!A331285_ht) exit(1);
    A331285_hcap = ncap;
    for (size_t d = 0; d < A331285_dn; d++) {
        size_t h = (size_t)A331285_hash(A331285_dv + d * A331285_NP) & (ncap - 1);
        while (A331285_ht[h] != 0) h = (h + 1) & (ncap - 1);
        A331285_ht[h] = (uint32_t)(d + 1);
    }
}

static void A331285_process(uint64_t k)
{
    if (k > A331285_S) {
        uint64_t L = A331285_S ? 2 * A331285_S : ((uint64_t)1 << 16);
        while (L < k) L *= 2;
        A331285_sieve(L);
    }
    if (A331285_hcap == 0) A331285_rehash(1024);

    uint32_t vec[A331285_NP];
    memset(vec, 0, sizeof(vec));

    uint32_t ids[64], es[64];
    int f = 0;
    uint64_t m = k;
    while (m > 1) {
        uint32_t p = A331285_spf[m];
        uint32_t e = 0;
        while (m % p == 0) { m /= p; e++; }
        uint32_t id = A331285_pidx[p];
        int pos = f++;
        while (pos > 0 && ids[pos - 1] < id) {
            ids[pos] = ids[pos - 1];
            es[pos] = es[pos - 1];
            pos--;
        }
        ids[pos] = id;
        es[pos] = e;
    }
    uint32_t running = 0;
    for (int t = 0; t < f; t++) {
        running += es[t];
        uint32_t nxt = (t + 1 < f) ? ids[t + 1] : 0;
        uint32_t span = ids[t] - nxt;
        uint32_t r = running + 1;   /* <= 64 */
        for (int i = 0; i < A331285_NP && r > 1; i++)
            while (r % A331285_sp[i] == 0) { r /= A331285_sp[i]; vec[i] += span; }
    }

    size_t h = (size_t)A331285_hash(vec) & (A331285_hcap - 1);
    uint32_t c;
    for (;;) {
        uint32_t e = A331285_ht[h];
        if (e == 0) {
            if (A331285_dn >= A331285_dcap) {
                A331285_dcap = A331285_dcap ? 2 * A331285_dcap : 1024;
                uint32_t *nv = (uint32_t *)realloc(A331285_dv,
                    A331285_dcap * A331285_NP * sizeof(uint32_t));
                uint32_t *nc = (uint32_t *)realloc(A331285_dc,
                    A331285_dcap * sizeof(uint32_t));
                if (!nv || !nc) exit(1);
                A331285_dv = nv; A331285_dc = nc;
            }
            memcpy(A331285_dv + A331285_dn * A331285_NP, vec, sizeof(vec));
            A331285_dc[A331285_dn] = 1;
            A331285_dn++;
            A331285_ht[h] = (uint32_t)A331285_dn;
            c = 1;
            if (2 * A331285_dn >= A331285_hcap) A331285_rehash(2 * A331285_hcap);
            break;
        }
        if (memcmp(A331285_dv + (size_t)(e - 1) * A331285_NP, vec, sizeof(vec)) == 0) {
            c = ++A331285_dc[e - 1];
            break;
        }
        h = (h + 1) & (A331285_hcap - 1);
    }
    if (c > A331285_best) {
        A331285_best = c;
        if (c <= A331285_MAXN) A331285_first[c] = k;
    }
}

seq_t a(idx_t n)
{
    if (n < 1 || n > A331285_MAXN) return (seq_t)0;
    while (A331285_first[n] == 0) {
        A331285_K++;
        A331285_process(A331285_K);
    }
    return (seq_t)A331285_first[n];
}
