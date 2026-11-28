/*
 * A133645  Integers arising in A133677.
 * https://oeis.org/A133645
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = p*(2*p-1)/3 where p = prime(k), k = A133677(n), i.e. over
 *            primes p with p mod 3 != 1 taken in increasing order; computed
 *            by incremental trial-division prime search
 * Range:     u8 n <= 5, u16 n <= 35, u32 n <= 2410, u64 n <= 10018,
 *            u128 n <= 10018, big any n
 * Validated: full, pass, 10018 terms through n = 10018 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static uint64_t *pl_primes = NULL;
static size_t pl_cap = 0, pl_len = 0;
static uint64_t pl_next = 2;

static seq_t *pl_cache = NULL;
static size_t pl_ccap = 0, pl_clen = 0;

static void pl_extend(size_t n)
{
    while (pl_clen < n) {
        uint64_t cand = pl_next++;
        int isp = 1;
        for (size_t j = 0; j < pl_len; ++j) {
            uint64_t q = pl_primes[j];
            if (q * q > cand) break;
            if (cand % q == 0) { isp = 0; break; }
        }
        if (!isp) continue;
        if (pl_len >= pl_cap) {
            size_t nc = pl_cap ? pl_cap * 2 : 64;
            uint64_t *t = (uint64_t *)realloc(pl_primes, nc * sizeof(uint64_t));
            if (!t) abort();
            pl_primes = t;
            pl_cap = nc;
        }
        pl_primes[pl_len++] = cand;
        if (cand % 3 != 1) {
            if (pl_clen >= pl_ccap) {
                size_t nc = pl_ccap ? pl_ccap * 2 : 64;
                seq_t *t = mem_resize(seq_t, pl_cache, nc);
                if (!t) abort();
                pl_cache = t;
                pl_ccap = nc;
            }
            seq_t p = (seq_t)cand;
            pl_cache[pl_clen++] = p * (2 * p - 1) / 3;
        }
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    pl_extend((size_t)n);
    return pl_cache[(size_t)n - 1];
}
