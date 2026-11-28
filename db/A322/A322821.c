/*
 * A322821  a(1) = 0; for n > 1, a(n) = A000265(A048675(n)).
 * https://oeis.org/A322821
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 0; for n > 1, a(n) = A000265(A048675(n)), where
 *            A048675(n) = Sum_{p^e || n} e*2^(PrimePi(p)-1) and A000265 = odd
 *            part. The sum is built as a multiword bit vector, its trailing
 *            zero bits are dropped, and the rest is converted to seq_t
 * Range:     u8 n <= 45, u16 n <= 117, u32 n <= 273, u64 n <= 625,
 *            u128 n <= 1453, big any n
 * Validated: full, pass, 4096 terms through n = 4096 (2026-11-26)
 * Helpers:   factor_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/factor_u64.h"

static uint32_t *A322821_pc = NULL;   /* A322821_pc[i] = number of primes <= i */
static uint64_t A322821_pc_lim = 0;   /* table covers 0..A322821_pc_lim-1 */

static void A322821_build_pc(uint64_t need)
{
    uint64_t lim = A322821_pc_lim * 2;
    if (lim < need) lim = need;
    if (lim < 1024) lim = 1024;
    unsigned char *comp = (unsigned char *)calloc((size_t)lim, 1);
    uint32_t *pc = (uint32_t *)malloc((size_t)lim * sizeof(uint32_t));
    if (!comp || !pc) { free(comp); free(pc); return; }
    for (uint64_t i = 2; i * i < lim; ++i)
        if (!comp[i])
            for (uint64_t j = i * i; j < lim; j += i) comp[j] = 1;
    uint32_t c = 0;
    for (uint64_t i = 0; i < lim; ++i) {
        if (i >= 2 && !comp[i]) ++c;
        pc[i] = c;
    }
    free(comp);
    free(A322821_pc);
    A322821_pc = pc;
    A322821_pc_lim = lim;
}

static uint64_t A322821_prime_index(uint64_t p)
{
    if (p >= A322821_pc_lim) A322821_build_pc(p + 1);
    if (p >= A322821_pc_lim) return 0;
    return (uint64_t)A322821_pc[p];
}

static void A322821_add_shifted(uint64_t *w, size_t nw, uint64_t e, uint64_t s)
{
    size_t idx = (size_t)(s / 64);
    unsigned b = (unsigned)(s % 64);
    uint64_t lo = e << b;
    uint64_t hi = b ? (e >> (64 - b)) : 0;
    uint64_t old = w[idx];
    w[idx] = old + lo;
    uint64_t carry = (w[idx] < old) ? 1 : 0;
    size_t i = idx + 1;
    uint64_t add = hi + carry; /* hi < 2^63, so no overflow */
    while (add && i < nw) {
        old = w[i];
        w[i] = old + add;
        add = (w[i] < old) ? 1 : 0;
        ++i;
    }
}

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)0;

    uint64_t primes[64];
    uint64_t exps[64];
    size_t cnt = 0;
    factor_u64((uint64_t)n, primes, exps, &cnt);

    uint64_t shifts[64];
    uint64_t maxs = 0;
    for (size_t i = 0; i < cnt; ++i) {
        uint64_t k = A322821_prime_index(primes[i]);
        shifts[i] = (k > 0) ? k - 1 : 0;
        if (shifts[i] > maxs) maxs = shifts[i];
    }

    size_t nw = (size_t)(maxs / 64) + 4;
    uint64_t *w = (uint64_t *)calloc(nw, sizeof(uint64_t));
    if (!w) return (seq_t)0;

    for (size_t i = 0; i < cnt; ++i)
        A322821_add_shifted(w, nw, exps[i], shifts[i]);

    long long lowbit = -1, highbit = -1;
    for (size_t i = 0; i < nw; ++i) {
        if (w[i]) {
            for (unsigned b = 0; b < 64; ++b)
                if ((w[i] >> b) & 1) { lowbit = (long long)(i * 64 + b); break; }
            break;
        }
    }
    for (size_t i = nw; i-- > 0;) {
        if (w[i]) {
            for (int b = 63; b >= 0; --b)
                if ((w[i] >> b) & 1) { highbit = (long long)(i * 64 + (size_t)b); break; }
            break;
        }
    }

    seq_t res = 0;
    if (lowbit >= 0) {
        for (long long bit = highbit; bit >= lowbit; --bit) {
            uint64_t bv = (w[(size_t)bit / 64] >> ((unsigned)bit % 64)) & 1;
            res = (res << 1) | (seq_t)bv;
        }
    }
    free(w);
    return res;
}
