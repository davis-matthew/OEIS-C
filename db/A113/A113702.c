/*
 * A113702  Trajectory of 10 under map k -> A111273(k).
 * https://oeis.org/A113702
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 10, a(n) = A111273(a(n-1)), where A111273(k) is the
 *            smallest divisor of T(k) = k*(k+1)/2 not used earlier. A111273
 *            is computed in order: divisors come from factoring k and k+1
 *            with a smallest-prime-factor sieve, and the values already used
 *            are kept in a hash set
 * Range:     u8 n <= 8, u16 n <= 75, u32 n <= 81, u64 n <= 81, u128 n <= 81,
 *            big any n
 * Validated: full, pass, 82 terms through n = 81 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "../utils/mem.h"

/* ---- smallest prime factor sieve (grown on demand) ---- */
static uint32_t *A113702_spf = NULL;
static uint64_t A113702_spf_lim = 0;

static void A113702_sieve_to(uint64_t need)
{
    if (need <= A113702_spf_lim) return;
    uint64_t nl = A113702_spf_lim * 2;
    if (nl < need) nl = need;
    if (nl < 65536) nl = 65536;
    free(A113702_spf);
    A113702_spf = (uint32_t *)calloc((size_t)nl + 1, sizeof(uint32_t));
    for (uint64_t i = 2; i <= nl; ++i) {
        if (A113702_spf[i] == 0) {
            A113702_spf[i] = (uint32_t)i;
            if (i * i <= nl)
                for (uint64_t j = i * i; j <= nl; j += i)
                    if (A113702_spf[j] == 0) A113702_spf[j] = (uint32_t)i;
        }
    }
    A113702_spf_lim = nl;
}

/* ---- hash set of used values (keys >= 1, 0 = empty) ---- */
static uint64_t *A113702_hs = NULL;
static size_t A113702_hs_cap = 0;   /* power of two */
static size_t A113702_hs_cnt = 0;

static size_t A113702_hash(uint64_t x, size_t cap)
{
    x ^= x >> 31;
    x *= 0x9E3779B97F4A7C15ULL;
    x ^= x >> 29;
    return (size_t)(x & (uint64_t)(cap - 1));
}

static bool A113702_hs_has(uint64_t x)
{
    if (A113702_hs_cap == 0) return false;
    size_t h = A113702_hash(x, A113702_hs_cap);
    while (A113702_hs[h] != 0) {
        if (A113702_hs[h] == x) return true;
        h = (h + 1) & (A113702_hs_cap - 1);
    }
    return false;
}

static void A113702_hs_insert_raw(uint64_t *tab, size_t cap, uint64_t x)
{
    size_t h = A113702_hash(x, cap);
    while (tab[h] != 0) {
        if (tab[h] == x) return;
        h = (h + 1) & (cap - 1);
    }
    tab[h] = x;
}

static void A113702_hs_add(uint64_t x)
{
    if ((A113702_hs_cnt + 1) * 2 > A113702_hs_cap) {
        size_t nc = A113702_hs_cap ? A113702_hs_cap * 2 : 4096;
        uint64_t *nt = (uint64_t *)calloc(nc, sizeof(uint64_t));
        for (size_t i = 0; i < A113702_hs_cap; ++i)
            if (A113702_hs[i]) A113702_hs_insert_raw(nt, nc, A113702_hs[i]);
        free(A113702_hs);
        A113702_hs = nt;
        A113702_hs_cap = nc;
    }
    A113702_hs_insert_raw(A113702_hs, A113702_hs_cap, x);
    A113702_hs_cnt++;
}

/* ---- A111273 computed sequentially ---- */
static uint64_t *A111273_seq = NULL;
static size_t A111273_len = 0;
static size_t A111273_cap = 0;
static uint64_t *A113702_divs = NULL;
static size_t A113702_divs_cap = 0;

static int A113702_cmp(const void *x, const void *y)
{
    uint64_t p = *(const uint64_t *)x, q = *(const uint64_t *)y;
    if (p < q) return -1;
    return p > q;
}

static void A113702_factor_into(uint64_t m, uint64_t *pr, int *ex, int *cnt)
{
    while (m > 1) {
        uint64_t p = A113702_spf[m];
        int e = 0;
        while (m % p == 0) { m /= p; ++e; }
        int j;
        for (j = 0; j < *cnt; ++j) if (pr[j] == p) { ex[j] += e; break; }
        if (j == *cnt) { pr[*cnt] = p; ex[*cnt] = e; (*cnt)++; }
    }
}

static uint64_t A111273_a(uint64_t n)
{
    if (n == 0) return 0;
    if (n > A111273_len) {
        if (A111273_cap < n) {
            size_t nc = A111273_cap ? A111273_cap * 2 : 1024;
            while (nc < n) nc <<= 1;
            A111273_seq = (uint64_t *)realloc(A111273_seq, nc * sizeof(uint64_t));
            A111273_cap = nc;
        }
        A113702_sieve_to(n + 1);
        for (uint64_t i = A111273_len; i < n; ++i) {
            uint64_t k = i + 1;
            uint64_t pr[64];
            int ex[64], cnt = 0;
            A113702_factor_into(k, pr, ex, &cnt);
            A113702_factor_into(k + 1, pr, ex, &cnt);
            for (int j = 0; j < cnt; ++j)
                if (pr[j] == 2) { ex[j] -= 1; break; }
            /* divisor count */
            size_t nd = 1;
            for (int j = 0; j < cnt; ++j) nd *= (size_t)(ex[j] + 1);
            if (A113702_divs_cap < nd) {
                size_t nc = A113702_divs_cap ? A113702_divs_cap : 1024;
                while (nc < nd) nc <<= 1;
                A113702_divs = (uint64_t *)realloc(A113702_divs, nc * sizeof(uint64_t));
                A113702_divs_cap = nc;
            }
            size_t dl = 1;
            A113702_divs[0] = 1;
            for (int j = 0; j < cnt; ++j) {
                size_t base = dl;
                uint64_t pp = 1;
                for (int e = 1; e <= ex[j]; ++e) {
                    pp *= pr[j];
                    for (size_t t = 0; t < base; ++t)
                        A113702_divs[dl++] = A113702_divs[t] * pp;
                }
            }
            qsort(A113702_divs, dl, sizeof(uint64_t), A113702_cmp);
            uint64_t ans = 0;
            for (size_t j = 0; j < dl; ++j) {
                if (!A113702_hs_has(A113702_divs[j])) { ans = A113702_divs[j]; break; }
            }
            A111273_seq[i] = ans;
            A113702_hs_add(ans);
            A111273_len = (size_t)(i + 1);
        }
    }
    return A111273_seq[n - 1];
}

/* ---- trajectory ---- */
static uint64_t *A113702_traj = NULL;
static size_t A113702_len = 0;
static size_t A113702_cap = 0;

seq_t a(idx_t n)
{
    if (A113702_len == 0) {
        A113702_cap = 64;
        A113702_traj = (uint64_t *)malloc(A113702_cap * sizeof(uint64_t));
        A113702_traj[0] = 10;
        A113702_len = 1;
    }
    while (A113702_len <= (size_t)n) {
        if (A113702_len >= A113702_cap) {
            A113702_cap *= 2;
            A113702_traj = (uint64_t *)realloc(A113702_traj, A113702_cap * sizeof(uint64_t));
        }
        A113702_traj[A113702_len] = A111273_a(A113702_traj[A113702_len - 1]);
        A113702_len++;
    }
    return (seq_t)A113702_traj[(size_t)n];
}
