/*
 * A162407  a(n) = A162406(n+1) - A162406(n).
 * https://oeis.org/A162407
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = A162406(n+1) - A162406(n), where A162406(0)=1 and
 *            A162406(n) = A162406(n-1) + (largest earlier term whose binary
 *            form is a substring of binary n)
 * Range:     u8 n <= 46, u16 n <= 83, u32 n <= 83, u64 n <= 83, u128 n <= 83,
 *            big any n
 * Validated: partial, pass, 84 terms through n = 83 (2026-11-21)
 * Helpers:   bit_length, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/bit_length.h"
#include "../utils/mem.h"

static unsigned A162406_bitlen(uint64_t x)
{
    unsigned len = 0;
    if (x == 0) return 1;
    while (x) {
        ++len;
        x >>= 1;
    }
    return len;
}

static seq_t A162406_a(idx_t n)
{
    static seq_t *cache = NULL;
    static size_t cap   = 0;
    static size_t sz    = 0;

    size_t need = (size_t)n + 1;
    if (need > cap) {
        size_t new_cap = cap ? cap * 2 : 1;
        while (new_cap < need) new_cap *= 2;
        seq_t *new_cache = mem_new(seq_t, new_cap);
        for (size_t i = 0; i < sz; ++i) new_cache[i] = cache[i];
        if (cache) mem_free(cache);
        cache = new_cache;
        cap   = new_cap;
    }

    if (sz == 0) {
        cache[0] = (seq_t)1;
        sz = 1;
    }

    for (size_t ii = sz; ii <= (size_t)n; ++ii) {
        uint64_t n_val = (uint64_t)ii;
        unsigned len_n = A162406_bitlen(n_val);
        seq_t M = (seq_t)0;

        for (size_t jj = ii; jj-- > 0; ) {
            seq_t val = cache[jj];
            unsigned len_v = bit_length(val);
            if (len_v > len_n) continue;

            uint64_t v64 = (uint64_t)val;
            uint64_t mask = (len_v == 64) ? ~0ULL
                                          : (((uint64_t)1 << len_v) - 1);
            unsigned max_shift = len_n - len_v;
            for (unsigned shift = 0; shift <= max_shift; ++shift) {
                if (((n_val >> shift) & mask) == v64) {
                    M = val;
                    goto found_match;
                }
            }
        }
found_match:
        cache[ii] = cache[ii - 1] + M;
    }

    if ((size_t)n + 1 > sz) sz = (size_t)n + 1;
    return cache[n];
}

seq_t a(idx_t n)
{
    seq_t hi = A162406_a(n + 1);
    seq_t lo = A162406_a(n);
    return hi - lo;
}
