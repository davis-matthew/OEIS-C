/*
 * A389899  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A343029(A126760(i)) = A343029(A126760(j)) and
 *          A343030(A126760(i)) = A343030(A126760(j)) for all i, j >= 0.
 * https://oeis.org/A389899
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A361020(A126760(n)); A361020 is the restricted growth
 *            transform of the pairs [A343029(m), A343030(m)]
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65538 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static idx_t A389899_A126760(idx_t n)
{
    idx_t result = 0;
    idx_t m = n;
    while (m > 0) {
        idx_t r = m % 6;
        if (r == 1) { result = 2 * ((m - 1) / 6) + 1; break; }
        if (r == 5) { result = 2 * ((m - 5) / 6) + 2; break; }
        if ((m & 1) == 0) { m >>= 1; continue; }
        if (m % 3 == 0) { m /= 3; continue; }
        break;
    }
    return result;
}

static void A389899_pair(idx_t n, unsigned *e, unsigned *o)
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

static uint32_t *A389899_vals = 0;
static idx_t A389899_cnt = 0;
static idx_t A389899_cap = 0;
static unsigned A389899_pe[8192], A389899_po[8192];
static unsigned A389899_np = 0;

static uint32_t A389899_rgs(idx_t n)
{
    if (n >= A389899_cap) {
        idx_t nc = A389899_cap ? A389899_cap : 1024;
        while (nc <= n) nc *= 2;
        A389899_vals = (uint32_t *)realloc(A389899_vals, (size_t)nc * sizeof(uint32_t));
        A389899_cap = nc;
    }
    while (A389899_cnt <= n) {
        unsigned e, o, k;
        A389899_pair(A389899_cnt, &e, &o);
        for (k = 0; k < A389899_np; k++)
            if (A389899_pe[k] == e && A389899_po[k] == o) break;
        if (k == A389899_np) {
            A389899_pe[k] = e;
            A389899_po[k] = o;
            A389899_np++;
        }
        A389899_vals[A389899_cnt] = k + 1;
        A389899_cnt++;
    }
    return A389899_vals[n];
}

seq_t a(idx_t n)
{
    return (seq_t)A389899_rgs(A389899_A126760(n));
}
