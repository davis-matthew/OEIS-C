/*
 * A260084  Infinite sequence starting with a(0)=0 such that A(a(k)) = a(k-1)
 *          for all k>=1, where A(n) = n - A037445(n).
 * https://oeis.org/A260084
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2*A260124(n), where A260124 is the path 0,1,... with
 *            A(b(k)) = b(k-1), A(m) = m - A037445(m); computed by depth-first
 *            search over preimages
 * Range:     u8 n <= 43, u16 n <= 68, u32 n <= 68, u64 n <= 68, u128 n <= 68,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 68 (2026-11-21)
 * Helpers:   factor_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/factor_u64.h"

#define A260084_MAXD 70000

static unsigned A260084_popc(uint64_t x)
{
    unsigned c = 0;
    while (x) { x &= x - 1; ++c; }
    return c;
}

static uint64_t A260084_dinf(uint64_t n)
{
    uint64_t primes[64];
    uint64_t exps[64];
    size_t cnt = 0, i;
    uint64_t res = 1;
    if (n <= 1) return 1;
    factor_u64(n, primes, exps, &cnt);
    for (i = 0; i < cnt; ++i)
        res <<= A260084_popc(exps[i]);
    return res;
}

static uint64_t A260084_isqrt(uint64_t m)
{
    uint64_t lo = 0, hi = (uint64_t)1 << 32;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        if (mid * mid <= m) lo = mid; else hi = mid - 1;
    }
    return lo;
}

static uint64_t A260084_path[A260084_MAXD + 2];
static uint64_t A260084_start[A260084_MAXD + 2];
static uint64_t A260084_have = 0;

static void A260084_build(uint64_t D)
{
    uint64_t k = 1;
    A260084_path[0] = 0;
    A260084_start[1] = 1;
    while (k < D) {
        uint64_t prev = A260084_path[k - 1];
        uint64_t limit = prev + 2 * A260084_isqrt(prev + 1) + 6;
        uint64_t n = A260084_start[k];
        bool found = false;
        if (k == 1) {
            if (n <= 1) {
                A260084_path[1] = 1;
                A260084_start[1] = 2;
                found = true;
            }
        } else {
            for (; n <= limit; ++n) {
                if (n - A260084_dinf(n) == prev) {
                    A260084_path[k] = n;
                    A260084_start[k] = n + 1;
                    found = true;
                    break;
                }
            }
        }
        if (found) {
            ++k;
            A260084_start[k] = A260084_path[k - 1] + 1;
        } else {
            if (k == 1) break;
            --k;
        }
    }
    A260084_have = k;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (n >= A260084_have) {
        uint64_t D = (uint64_t)n + 41;
        if (D < 200) D = 200;
        if (D > A260084_MAXD) D = A260084_MAXD;
        A260084_build(D);
    }
    return (seq_t)2 * (seq_t)A260084_path[n];
}
