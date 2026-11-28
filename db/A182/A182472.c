/*
 * A182472  Smallest m such that A182458(m) = n.
 * https://oeis.org/A182472
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = least m with A182458(m) = n, where A182458(0) = 1,
 *            A182458(1) = 2, A182458(k) = (A182458(k-2)*A182458(k-1) + 1) mod
 *            k. Computed by an incremental scan of A182458 that records the
 *            first index of each value
 * Range:     u8 n <= 11, u16 n <= 302, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static idx_t *A182472_first = 0;   /* first index + 1 where value occurs, 0 = unseen */
static idx_t A182472_cap = 0;
static idx_t A182472_m = 0;        /* last index processed (valid once started) */
static idx_t A182472_p2 = 0, A182472_p1 = 0;
static int A182472_started = 0;

static void A182472_record(idx_t v, idx_t m)
{
    if (v >= A182472_cap) {
        idx_t nc = A182472_cap ? A182472_cap : 16;
        while (nc <= v) nc *= 2;
        idx_t *p = (idx_t *)realloc(A182472_first, (size_t)nc * sizeof(idx_t));
        if (!p) abort();
        for (idx_t i = A182472_cap; i < nc; i++) p[i] = 0;
        A182472_first = p;
        A182472_cap = nc;
    }
    if (A182472_first[v] == 0) A182472_first[v] = m + 1;
}

static void A182472_step(void)
{
    if (!A182472_started) {
        A182472_started = 1;
        A182472_record(1, 0);
        A182472_record(2, 1);
        A182472_p2 = 1;
        A182472_p1 = 2;
        A182472_m = 1;
        return;
    }
    idx_t m = A182472_m + 1;
    idx_t v = ((A182472_p2 % m) * (A182472_p1 % m) + 1) % m;
    A182472_p2 = A182472_p1;
    A182472_p1 = v;
    A182472_m = m;
    A182472_record(v, m);
}

seq_t a(idx_t n)
{
    while (!(n < A182472_cap && A182472_first[n] != 0))
        A182472_step();
    return (seq_t)(A182472_first[n] - 1);
}
