/*
 * A107910  A107909(n+1) - A107909(n).
 * https://oeis.org/A107910
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A107909(n+1) - A107909(n), where A107909 lists the
 *            numbers whose binary expansion has no "00" or has no "11"
 *            (computed by scanning)
 * Range:     u8 n <= 104, u16 n <= 104, u32 n <= 104, u64 n <= 104,
 *            u128 n <= 104, big any n
 * Validated: partial, pass, 105 terms through n = 104 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t *d107910_arr = NULL;
static size_t d107910_size = 0;
static size_t d107910_cap = 0;

static bool d107910_valid(uint64_t x)
{
    if ((x & (x >> 1)) == 0) return true;   /* no consecutive ones */
    unsigned len = 0;
    uint64_t t = x;
    while (t) { ++len; t >>= 1; }
    uint64_t mask = (len >= 64) ? ~(uint64_t)0 : (((uint64_t)1 << len) - 1);
    uint64_t z = (~x) & mask;
    return (z & (z >> 1)) == 0;             /* no consecutive zeros */
}

static void d107910_extend(size_t need)
{
    if (d107910_size > need) return;
    if (d107910_cap < need + 1) {
        size_t nc = d107910_cap ? d107910_cap : 64;
        while (nc < need + 1) nc <<= 1;
        d107910_arr = (uint64_t *)realloc(d107910_arr, nc * sizeof(uint64_t));
        d107910_cap = nc;
    }
    uint64_t v = d107910_size ? d107910_arr[d107910_size - 1] + 1 : 0;
    while (d107910_size <= need) {
        if (d107910_valid(v)) d107910_arr[d107910_size++] = v;
        ++v;
    }
}

seq_t a(idx_t n)
{
    d107910_extend((size_t)n + 1);
    return (seq_t)(d107910_arr[n + 1] - d107910_arr[n]);
}
