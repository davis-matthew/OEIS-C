/*
 * A173569  Least number k such that the function described in A137921 equals
 *          n.
 * https://oeis.org/A173569
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = min{ k : A137921(k) = n }, where A137921(k) = d(k) - #{ d
 *            : d(d+1) | k }. Computed by search: an exact sieve of A137921
 *            for k <= 2^22, then a pruned depth-first search over 113-smooth
 *            k <= B (B grows by factors of 4), keeping only k with d(k) >= n
 * Range:     u8 n <= 12, u16 n <= 85, u32 n <= 654, u64 n <= 1428,
 *            u128 n <= 1436, big n <= 1435
 * Validated: full, timeout, 1378 terms through n = 1435 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

#define A173569_L ((uint64_t)1 << 22)
#define A173569_FSZ 4096u
#define A173569_DIVCAP ((uint64_t)1 << 17)
#define A173569_MEMO 65536u

static const uint64_t A173569_P[] = {
    2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47,
    53, 59, 61, 67, 71, 73, 79, 83, 89, 97, 101, 103, 107, 109, 113
};
#define A173569_NP ((int)(sizeof(A173569_P) / sizeof(A173569_P[0])))

static uint32_t *A173569_first = NULL;
static uint64_t *A173569_memo = NULL;
static uint64_t *A173569_div = NULL;

static uint64_t A173569_B, A173569_best, A173569_n;
static uint64_t A173569_pr[64];
static unsigned A173569_ex[64];
static int A173569_depth = 0;

static void A173569_sieve(void)
{
    uint64_t L = A173569_L;
    uint16_t *c = (uint16_t *)calloc((size_t)(L + 1), sizeof(uint16_t));
    A173569_first = (uint32_t *)calloc(A173569_FSZ, sizeof(uint32_t));
    if (!c || !A173569_first) { free(c); return; }
    for (uint64_t i = 1; i <= L; ++i)
        for (uint64_t j = i; j <= L; j += i)
            c[j]++;
    for (uint64_t d = 1; d * (d + 1) <= L; ++d) {
        uint64_t s = d * (d + 1);
        for (uint64_t j = s; j <= L; j += s)
            c[j]--;
    }
    for (uint64_t k = L; k >= 1; --k)
        if (c[k] < A173569_FSZ) A173569_first[c[k]] = (uint32_t)k;
    free(c);
}

static uint64_t A173569_eval(uint64_t k)
{
    uint64_t *dv = A173569_div;
    size_t cnt = 1;
    dv[0] = 1;
    for (int i = 0; i < A173569_depth; ++i) {
        size_t old = cnt;
        uint64_t mult = 1;
        for (unsigned e = 1; e <= A173569_ex[i]; ++e) {
            mult *= A173569_pr[i];
            for (size_t t = 0; t < old; ++t) dv[cnt++] = dv[t] * mult;
        }
    }
    uint64_t special = 0;
    for (size_t t = 0; t < cnt; ++t)
        if (k % (dv[t] + 1) == 0) special++;
    return (uint64_t)cnt - special;
}

static uint64_t A173569_lim(void)
{
    if (A173569_best && A173569_best - 1 < A173569_B) return A173569_best - 1;
    return A173569_B;
}

static void A173569_dfs(int i, uint64_t k, uint64_t dcur)
{
    uint64_t lim = A173569_lim();
    if (k > lim) return;
    if (i < A173569_NP) {
        uint64_t r = lim / k;
        unsigned t = 0;
        while (r >= A173569_P[i]) { r /= A173569_P[i]; t++; }
        if (t > 40) t = 40;
        if ((dcur << t) < A173569_n) return;
    } else if (dcur < A173569_n) {
        return;
    }
    if (dcur >= A173569_n && dcur <= A173569_DIVCAP) {
        if (A173569_eval(k) == A173569_n && (A173569_best == 0 || k < A173569_best))
            A173569_best = k;
    }
    for (int j = i; j < A173569_NP; ++j) {
        uint64_t p = A173569_P[j];
        lim = A173569_lim();
        if (k > lim / p) break;
        uint64_t kk = k;
        unsigned e = 0;
        while (kk <= lim / p) {
            kk *= p;
            e++;
            A173569_pr[A173569_depth] = p;
            A173569_ex[A173569_depth] = e;
            A173569_depth++;
            A173569_dfs(j + 1, kk, dcur * (uint64_t)(e + 1));
            A173569_depth--;
            lim = A173569_lim();
        }
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (!A173569_memo) {
        A173569_memo = (uint64_t *)calloc(A173569_MEMO, sizeof(uint64_t));
        if (!A173569_memo) return (seq_t)0;
    }
    if (n < A173569_MEMO && A173569_memo[n]) return (seq_t)A173569_memo[n];
    if (!A173569_first) A173569_sieve();
    if (!A173569_first) return (seq_t)0;
    if (n < A173569_FSZ && A173569_first[n]) return (seq_t)A173569_first[n];
    if (!A173569_div) {
        A173569_div = (uint64_t *)malloc((size_t)A173569_DIVCAP * sizeof(uint64_t));
        if (!A173569_div) return (seq_t)0;
    }
    uint64_t res = 0;
    for (uint64_t B = A173569_L * 4; B <= ((uint64_t)1 << 52); B *= 4) {
        A173569_B = B;
        A173569_best = 0;
        A173569_n = (uint64_t)n;
        A173569_depth = 0;
        A173569_dfs(0, 1, 1);
        if (A173569_best) { res = A173569_best; break; }
    }
    if (n < A173569_MEMO) A173569_memo[n] = res;
    return (seq_t)res;
}
