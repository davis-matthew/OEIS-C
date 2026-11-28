/*
 * A070242  a(n) = Card( k>0 : sigma(k)=sigma(n) ).
 * https://oeis.org/A070242
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = #{k : sigma(k) = sigma(n)}; every such k is < sigma(n) (k = 1 aside)
 * Range:     u8 n <= 16384, u16 n <= 16384, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

/* sigma(k) >= k + 1 for k > 1, so every k with sigma(k) = s lies in [1, s].
   Sieve sigma up to L >= sigma(n) and count, per value v <= L, how many k <= L
   have sigma(k) = v (all such k are <= v <= L, so the counts are complete). */
static uint64_t *sg = NULL;
static uint32_t *cnt = NULL;
static uint64_t L = 0;

static void build(uint64_t NL)
{
    free(sg); free(cnt);
    sg = (uint64_t *)calloc(NL + 1, sizeof(uint64_t));
    cnt = (uint32_t *)calloc(NL + 1, sizeof(uint32_t));
    for (uint64_t d = 1; d <= NL; d++)
        for (uint64_t j = d; j <= NL; j += d) sg[j] += d;
    for (uint64_t k = 1; k <= NL; k++)
        if (sg[k] <= NL) cnt[sg[k]]++;
    L = NL;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n, s;
    if (m > L) build(m < 2 * L ? 2 * L : m);
    s = sg[m];
    if (s > L) build(s < 2 * L ? 2 * L : s);
    return (seq_t)cnt[s];
}
