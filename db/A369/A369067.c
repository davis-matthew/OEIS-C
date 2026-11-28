/*
 * A369067  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A369066(i) = A369066(j) for all i, j >= 0.
 * https://oeis.org/A369067
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth transform of A369066: a(n) = 1 +
 *            (number of distinct values among A369066(0..n) first seen before
 *            the first occurrence of A369066(n)); computed by scanning n
 *            upward and memoizing
 * Range:     u8 n <= 55, u16 n <= 483, u32 n <= 15855, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65538 terms through n = 65537 (2026-11-26)
 * Helpers:   factor_u64, gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/factor_u64.h"
#include "../utils/gcd.h"
#include "../utils/mem.h"

static uint64_t D_pf[64];
static uint64_t D_ex[64];
static uint64_t D_cur[64];
static size_t D_cnt;
static size_t D_suma;

static void D_dfs(size_t idx, seq_t d, size_t sum_b, seq_t *accum)
{
    if (idx == D_cnt) {
        seq_t dprime = 0;
        for (size_t j = 0; j < D_cnt; ++j) {
            uint64_t bj = D_cur[j];
            if (!bj) continue;
            seq_t term = d / (seq_t)D_pf[j];
            term *= (seq_t)bj;
            dprime += term;
        }
        seq_t g = gcd(d, dprime);
        seq_t ratio = dprime / g;
        if (((D_suma - sum_b) & 1) != 0) *accum -= ratio;
        else *accum += ratio;
        return;
    }
    seq_t d_val = d;
    for (uint64_t e = 0; e <= D_ex[idx]; ++e) {
        D_cur[idx] = e;
        D_dfs(idx + 1, d_val, sum_b + (size_t)e, accum);
        d_val *= (seq_t)D_pf[idx];
    }
}

static seq_t A369069_a(uint64_t m)
{
    if (m < 1) return 0;
    factor_u64(m, D_pf, D_ex, &D_cnt);
    D_suma = 0;
    for (size_t i = 0; i < D_cnt; ++i) { D_suma += (size_t)D_ex[i]; D_cur[i] = 0; }
    seq_t result = 0;
    D_dfs(0, (seq_t)1, 0, &result);
    return result;
}

static uint64_t A005940_a(uint64_t n)
{
    static const uint64_t primes[] = {
        2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67, 71
    };
    uint64_t m = n - 1;
    uint64_t result = 1;
    size_t i = 1;
    while (m > 0) {
        if (m & 1) {
            if (i - 1 < 20) result *= primes[i - 1];
            m = (m - 1) / 2;
        } else {
            m /= 2;
            i++;
        }
    }
    return result;
}

static seq_t A369066_a(idx_t n)
{
    uint64_t m = A005940_a((uint64_t)n + 1);
    return A369069_a(m);
}

#define A369067_CAP 65536

static seq_t *A369067_distinct = 0;
static size_t A369067_ndist = 0;
static uint32_t *A369067_rgs = 0;
static size_t A369067_len = 0;
static size_t A369067_alloc = 0;

seq_t a(idx_t n)
{
    if (!A369067_distinct) A369067_distinct = mem_new(seq_t, A369067_CAP);
    if ((size_t)n >= A369067_len) {
        size_t need = (size_t)n + 1;
        if (need > A369067_alloc) {
            size_t na = A369067_alloc ? A369067_alloc : 1024;
            while (na < need) na *= 2;
            A369067_rgs = (uint32_t *)realloc(A369067_rgs, na * sizeof(uint32_t));
            A369067_alloc = na;
        }
        for (size_t i = A369067_len; i < need; ++i) {
            seq_t v = A369066_a((idx_t)i);
            size_t k = 0;
            while (k < A369067_ndist && !(A369067_distinct[k] == v)) ++k;
            if (k == A369067_ndist && k < A369067_CAP) {
                A369067_distinct[k] = v;
                A369067_ndist++;
            }
            A369067_rgs[i] = (uint32_t)(k + 1);
        }
        A369067_len = need;
    }
    return (seq_t)A369067_rgs[(size_t)n];
}
