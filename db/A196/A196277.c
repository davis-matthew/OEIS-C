/*
 * A196277  Numbers m such that A196274(m) > 1.
 * https://oeis.org/A196277
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} A047846(k): the position among the odd
 *            nonprimes (A014076) of the end of the n-th run of consecutive
 *            odd nonprimes; computed by a scan with trial-division primality
 * Range:     u8 n <= 106, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static bool A196277_isp(uint64_t x)
{
    if (x < 2) return false;
    if (x % 2 == 0) return x == 2;
    for (uint64_t d = 3; d <= x / d; d += 2)
        if (x % d == 0) return false;
    return true;
}

static uint64_t *A196277_ends = NULL;
static size_t A196277_found = 0;
static size_t A196277_cap = 0;
static uint64_t A196277_next = 1;   /* next odd number to examine */
static uint64_t A196277_count = 0;  /* odd nonprimes seen so far */

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    size_t want = (size_t)n;
    while (A196277_found < want) {
        uint64_t x = A196277_next;
        A196277_next += 2;
        if (A196277_isp(x)) continue;
        A196277_count++;
        if (A196277_isp(x + 2)) {
            if (A196277_found >= A196277_cap) {
                size_t nc = A196277_cap ? A196277_cap * 2 : 1024;
                uint64_t *t = (uint64_t *)realloc(A196277_ends, nc * sizeof(uint64_t));
                if (!t) abort();
                A196277_ends = t;
                A196277_cap = nc;
            }
            A196277_ends[A196277_found++] = A196277_count;
        }
    }
    return (seq_t)A196277_ends[want - 1];
}
