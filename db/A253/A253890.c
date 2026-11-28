/*
 * A253890  a(n) = A253560(A253883(n)) = A122111((2*A122111(n)) - 1).
 * https://oeis.org/A253890
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A122111(2*A122111(n) - 1), where A122111 conjugates the
 *            partition given by the prime indices of n
 * Range:     u8 n <= 6, u16 n <= 12, u32 n <= 25, u64 n <= 33, u128 n <= 36,
 *            big any n
 * Validated: partial, pass, 36 terms through n = 36 (2026-11-21)
 * Helpers:   factor_u64, ipow_idx
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include "../utils/factor_u64.h"
#include "../utils/ipow_idx.h"

static uint64_t A253890_isqrt(uint64_t x)
{
    uint64_t r = 0;
    uint64_t bit = (uint64_t)1 << 62;
    while (bit > x) bit >>= 2;
    while (bit) {
        if (x >= r + bit) { x -= r + bit; r = (r >> 1) + bit; }
        else r >>= 1;
        bit >>= 2;
    }
    return r;
}

/* SHARED_HELPER: prime counting function pi(x) via Lucy_Hedgehog O(x^(3/4)) */
static uint64_t A253890_primepi(uint64_t x)
{
    if (x < 2) return 0;
    uint64_t r = A253890_isqrt(x);
    uint64_t *lo = (uint64_t *)malloc((size_t)(r + 2) * sizeof(uint64_t));
    uint64_t *hi = (uint64_t *)malloc((size_t)(r + 2) * sizeof(uint64_t));
    if (!lo || !hi) abort();
    for (uint64_t i = 0; i <= r; ++i) {
        lo[i] = i ? i - 1 : 0;
        hi[i] = i ? x / i - 1 : 0;
    }
    for (uint64_t p = 2; p <= r; ++p) {
        if (lo[p] == lo[p - 1]) continue;
        uint64_t sp = lo[p - 1];
        uint64_t p2 = p * p;
        uint64_t lim = x / p2;
        if (lim > r) lim = r;
        for (uint64_t i = 1; i <= lim; ++i) {
            uint64_t d = i * p;
            uint64_t v = (d <= r) ? hi[d] : lo[x / d];
            hi[i] -= v - sp;
        }
        for (uint64_t i = r; i >= p2; --i)
            lo[i] -= lo[i / p] - sp;
    }
    uint64_t res = hi[1];
    free(lo);
    free(hi);
    return res;
}

/* k-th prime for small k (k <= 128) */
static uint64_t A253890_small_prime(uint64_t k)
{
    static uint64_t pr[130];
    static size_t cnt = 0;
    uint64_t c = cnt ? pr[cnt - 1] + 1 : 2;
    while (cnt < k) {
        bool ok = true;
        for (size_t i = 0; i < cnt && pr[i] * pr[i] <= c; ++i)
            if (c % pr[i] == 0) { ok = false; break; }
        if (ok) pr[cnt++] = c;
        ++c;
    }
    return pr[k - 1];
}

static size_t A253890_groups(uint64_t m, uint64_t *gidx, uint64_t *gcnt, uint64_t *total)
{
    uint64_t pr[64];
    uint64_t ex[64];
    size_t pc = 0;
    *total = 0;
    if (m <= 1) return 0;
    factor_u64(m, pr, ex, &pc);
    for (size_t i = 0; i < pc; ++i) {
        gidx[i] = A253890_primepi(pr[i]);
        gcnt[i] = ex[i];
        *total += ex[i];
    }
    for (size_t i = 1; i < pc; ++i) {
        uint64_t x = gidx[i], y = gcnt[i];
        size_t j = i;
        while (j > 0 && gidx[j - 1] > x) {
            gidx[j] = gidx[j - 1];
            gcnt[j] = gcnt[j - 1];
            --j;
        }
        gidx[j] = x;
        gcnt[j] = y;
    }
    return pc;
}

static bool A253890_conj_u64(uint64_t m, uint64_t *out)
{
    uint64_t gidx[64], gcnt[64], total;
    size_t g = A253890_groups(m, gidx, gcnt, &total);
    uint64_t result = 1;
    uint64_t remaining = total;
    uint64_t last = 1;
    for (size_t i = 0; i < g; ++i) {
        uint64_t length = gidx[i] - last + 1;
        uint64_t p = A253890_small_prime(remaining);
        for (uint64_t t = 0; t < length; ++t) {
            unsigned __int128 w = (unsigned __int128)result * p;
            if (w >> 64) return false;
            result = (uint64_t)w;
        }
        remaining -= gcnt[i];
        last = gidx[i] + 1;
    }
    *out = result;
    return true;
}

static seq_t A253890_conj_seq(uint64_t m)
{
    uint64_t gidx[64], gcnt[64], total;
    size_t g = A253890_groups(m, gidx, gcnt, &total);
    seq_t result = (seq_t)1;
    uint64_t remaining = total;
    uint64_t last = 1;
    for (size_t i = 0; i < g; ++i) {
        uint64_t length = gidx[i] - last + 1;
        seq_t p = (seq_t)A253890_small_prime(remaining);
        result = result * ipow_idx(p, (idx_t)length);
        remaining -= gcnt[i];
        last = gidx[i] + 1;
    }
    return result;
}

seq_t a(idx_t n)
{
    uint64_t k;
    if (n <= 1) return (seq_t)1;
    if (!A253890_conj_u64((uint64_t)n, &k)) return (seq_t)0;
    if (k > (UINT64_MAX >> 1)) return (seq_t)0;
    uint64_t m = 2 * k - 1;
    return A253890_conj_seq(m);
}
