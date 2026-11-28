/*
 * A277896  a(n) = the least k > n for which A048675(k) = A048675(n), 0 if no
 *          such number exists (when n is a power of 2).
 * https://oeis.org/A277896
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k > n with A048675(k) = A048675(n), 0 if n is a
 *            power of 2. Computed by a pruned depth-first search over
 *            prime-exponent vectors whose weight sum(e_i * 2^(i-1)) equals
 *            A048675(n), using iterative deepening on an upper bound for k
 * Range:     u8 n <= 16, u16 n <= 192, u32 n <= 192, u64 n <= 192,
 *            u128 n <= 192, big any n
 * Validated: full, pass, 192 terms through n = 192 (2026-11-26)
 * Helpers:   factor_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/factor_u64.h"

static uint64_t *A277896_P = NULL;   /* 1-based list of primes */
static size_t A277896_cnt = 0;
static uint64_t A277896_lim = 0;

static void A277896_ensure(size_t need, uint64_t minlim)
{
    while (A277896_cnt < need || A277896_lim < minlim) {
        uint64_t nl = A277896_lim * 2;
        if (nl < 100) nl = 100;
        if (nl < minlim) nl = minlim;
        char *comp = (char *)calloc((size_t)nl + 1, 1);
        size_t c = 0;
        for (uint64_t i = 2; i <= nl; ++i) {
            if (!comp[i]) {
                ++c;
                for (uint64_t j = i * i; j <= nl; j += i) comp[j] = 1;
            }
        }
        free(A277896_P);
        A277896_P = (uint64_t *)malloc((c + 2) * sizeof(uint64_t));
        size_t k = 0;
        A277896_P[0] = 1;
        for (uint64_t i = 2; i <= nl; ++i)
            if (!comp[i]) A277896_P[++k] = i;
        free(comp);
        A277896_cnt = c;
        A277896_lim = nl;
    }
}

static size_t A277896_index(uint64_t p)
{
    size_t lo = 1, hi = A277896_cnt;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (A277896_P[mid] < p) lo = mid + 1; else hi = mid;
    }
    return lo;
}

static seq_t A277896_B;
static seq_t A277896_best;
static bool A277896_have;
static idx_t A277896_n;
static unsigned char *A277896_bits;
static uint64_t *A277896_F;

static void A277896_dfs(size_t i, uint64_t q, seq_t cur)
{
    if (i == 1) {
        seq_t v = cur;
        for (uint64_t j = 0; j < q; ++j) {
            if (v > A277896_B / 2) return;
            v *= 2;
        }
        if (v > A277896_n) {
            A277896_best = v;
            A277896_have = true;
            A277896_B = v - 1;
        }
        return;
    }
    /* lower bound: remaining q units at level i cost at least F[i]^q */
    {
        idx_t f = (idx_t)A277896_F[i];
        seq_t v = cur;
        for (uint64_t j = 0; j < q; ++j) {
            if (v > A277896_B / f) return;
            v *= f;
        }
    }
    idx_t p = (idx_t)A277896_P[i];
    seq_t c = cur;
    uint64_t lowbit = A277896_bits[i - 2];
    for (uint64_t e = 0; e <= q; ++e) {
        A277896_dfs(i - 1, 2 * (q - e) + lowbit, c);
        if (e == q) break;
        if (c > A277896_B / p) break;
        c *= p;
    }
}

seq_t a(idx_t n)
{
    if (n == 0 || (n & (n - 1)) == 0) return 0;

    uint64_t primes[64];
    uint64_t exps[64];
    size_t cnt = 0;
    factor_u64((uint64_t)n, primes, exps, &cnt);

    uint64_t maxp = 2;
    for (size_t i = 0; i < cnt; ++i)
        if (primes[i] > maxp) maxp = primes[i];
    A277896_ensure(1, maxp);

    size_t maxIdx = A277896_index(maxp);
    size_t L = maxIdx + 80;
    unsigned char *bits = (unsigned char *)calloc(L, 1);

    for (size_t i = 0; i < cnt; ++i) {
        size_t pos = A277896_index(primes[i]) - 1;
        uint64_t e = exps[i];
        unsigned carry = 0;
        size_t j = pos;
        while (e || carry) {
            unsigned s = (unsigned)bits[j] + (unsigned)(e & 1) + carry;
            bits[j] = (unsigned char)(s & 1);
            carry = s >> 1;
            e >>= 1;
            ++j;
        }
    }

    size_t h = L;
    while (h > 0 && !bits[h - 1]) --h;
    size_t top = h;               /* highest set bit index is h-1; prime index h */

    A277896_ensure(top + 1, 0);

    uint64_t *F = (uint64_t *)malloc((top + 2) * sizeof(uint64_t));
    F[1] = 2;
    for (size_t i = 2; i <= top; ++i) {
        uint64_t p = A277896_P[i];
        if (F[i - 1] < ((uint64_t)1 << 32) && F[i - 1] * F[i - 1] < p)
            F[i] = F[i - 1] * F[i - 1];
        else
            F[i] = p;
    }

    A277896_bits = bits;
    A277896_F = F;
    A277896_n = n;

    seq_t result = 0;
    seq_t B0 = 4;
    for (;;) {
        A277896_have = false;
        A277896_B = B0;
        A277896_best = 0;
        A277896_dfs(top, 1, (seq_t)1);
        if (A277896_have) { result = A277896_best; break; }
        seq_t nb = B0 * 2;
        if (nb < B0 || nb / 2 != B0) break;   /* overflow of seq_t */
        B0 = nb;
    }

    free(bits);
    free(F);
    return result;
}
