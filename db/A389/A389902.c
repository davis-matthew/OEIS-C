/*
 * A389902  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A343029(A025480(i)) = A343029(A025480(j)) and
 *          A343030(A025480(i)) = A343030(A025480(j)) for all i, j >= 0.
 * https://oeis.org/A389902
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A361020(A025480(n)); A361020 is the restricted growth
 *            transform of the pair [A343029(m), A343030(m)], computed by a
 *            scan with first-seen pair numbering
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65538 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t A389902_red(uint64_t n)
{
    while (n & 1ULL) n >>= 1;
    return n >> 1;
}

static void A389902_pair(uint64_t n, unsigned *e, unsigned *o)
{
    unsigned zeros = 0, ev = 0, od = 0;
    while (n) {
        if (n & 1ULL) {
            if (zeros & 1u) od++; else ev++;
        } else {
            zeros++;
        }
        n >>= 1;
    }
    *e = ev;
    *o = od;
}

static uint32_t *A389902_vals = 0;
static uint64_t A389902_cnt = 0;
static uint64_t A389902_cap = 0;
static unsigned A389902_pe[4096], A389902_po[4096];
static unsigned A389902_np = 0;

seq_t a(idx_t n)
{
    uint64_t m = A389902_red((uint64_t)n);
    if (m >= A389902_cap) {
        uint64_t nc = A389902_cap ? A389902_cap : 1024;
        while (nc <= m) nc *= 2;
        A389902_vals = (uint32_t *)realloc(A389902_vals, (size_t)nc * sizeof(uint32_t));
        A389902_cap = nc;
    }
    while (A389902_cnt <= m) {
        unsigned e, o, k;
        A389902_pair(A389902_cnt, &e, &o);
        for (k = 0; k < A389902_np; k++)
            if (A389902_pe[k] == e && A389902_po[k] == o) break;
        if (k == A389902_np) {
            A389902_pe[k] = e;
            A389902_po[k] = o;
            A389902_np++;
        }
        A389902_vals[A389902_cnt] = k + 1;
        A389902_cnt++;
    }
    return (seq_t)A389902_vals[m];
}
