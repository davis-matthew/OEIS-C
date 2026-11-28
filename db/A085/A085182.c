/*
 * A085182  n occurs A076050(n) (= A007001(n)+1) times.
 * https://oeis.org/A085182
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   n occurs A076050(n) times, where A076050 is the fixed point of
 *            the morphism x -> 2,3,...,x+1 starting from 2. a(n) is the least
 *            k with A076050(1) + ... + A076050(k) >= n
 * Range:     u8 n <= 77, u16 n <= 77, u32 n <= 77, u64 n <= 77, u128 n <= 77,
 *            big any n
 * Validated: partial, pass, 77 terms through n = 77 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>

static uint32_t *bw = NULL;   /* 1-based symbols of A076050 */
static uint64_t *ps = NULL;   /* prefix sums of those symbols */
static size_t blen = 0, bcap = 0, bnext = 1;

static void push_sym(uint32_t v)
{
    if (blen + 2 > bcap) {
        size_t nc = bcap ? bcap * 2 : 64;
        bw = (uint32_t *)realloc(bw, nc * sizeof(uint32_t));
        ps = (uint64_t *)realloc(ps, nc * sizeof(uint64_t));
        bcap = nc;
    }
    blen++;
    bw[blen] = v;
    ps[blen] = ps[blen - 1] + v;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (!bw) {
        bcap = 64;
        bw = (uint32_t *)malloc(bcap * sizeof(uint32_t));
        ps = (uint64_t *)malloc(bcap * sizeof(uint64_t));
        bw[0] = 0; ps[0] = 0;
        bw[1] = 2;          /* seed: the first symbol is 2 (gets rewritten as 2) */
        blen = 0; bnext = 1;
    }
    /* self-generating: the block of symbol i is 2,3,...,bw[i]+1 */
    while (ps[blen] < (uint64_t)n) {
        uint32_t x = bw[bnext++];
        for (uint32_t v = 2; v <= x + 1; v++) push_sym(v);
    }
    size_t lo = 1, hi = blen;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (ps[mid] >= (uint64_t)n) hi = mid; else lo = mid + 1;
    }
    return (seq_t)lo;
}
