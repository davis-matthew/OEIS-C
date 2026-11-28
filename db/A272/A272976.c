/*
 * A272976  Smallest index m such that A269502(m) = n.
 * https://oeis.org/A272976
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = smallest m with A269502(m) = n; found by sequentially
 *            computing A269502 and recording first occurrences
 * Range:     u8 n <= 29, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 60 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static bool *A272976_present = NULL;
static uint64_t *A272976_first = NULL;
static size_t A272976_cap = 0;
static uint64_t A272976_m = 0;

static void A272976_grow(size_t needed)
{
    if (needed <= A272976_cap)
        return;
    size_t nc = A272976_cap ? A272976_cap : 64;
    while (nc < needed)
        nc <<= 1;
    bool *p = (bool *)realloc(A272976_present, nc * sizeof(bool));
    if (!p) abort();
    A272976_present = p;
    uint64_t *f = (uint64_t *)realloc(A272976_first, nc * sizeof(uint64_t));
    if (!f) abort();
    A272976_first = f;
    memset(A272976_present + A272976_cap, 0, (nc - A272976_cap) * sizeof(bool));
    memset(A272976_first + A272976_cap, 0, (nc - A272976_cap) * sizeof(uint64_t));
    A272976_cap = nc;
}

static void A272976_step(void)
{
    uint64_t k = ++A272976_m;
    uint64_t val;
    if (k == 1) {
        val = 1;
    } else {
        unsigned L = 0;
        uint64_t t = k;
        while (t) { L++; t >>= 1; }
        val = 0;
        for (unsigned s = 0; s < L; ++s) {
            uint64_t sub = 0;
            for (unsigned e = s; e < L; ++e) {
                sub = (sub << 1) | ((k >> (L - 1 - e)) & 1ULL);
                if (sub >= A272976_cap)
                    break;
                if (sub > 0 && A272976_present[sub])
                    ++val;
            }
        }
    }
    A272976_grow((size_t)val + 1);
    A272976_present[val] = true;
    if (A272976_first[val] == 0)
        A272976_first[val] = k;
}

seq_t a(idx_t n)
{
    size_t idx = (size_t)n;
    A272976_grow(idx + 1);
    while (A272976_first[idx] == 0) {
        A272976_step();
        if (idx >= A272976_cap) A272976_grow(idx + 1);
    }
    return (seq_t)A272976_first[idx];
}
