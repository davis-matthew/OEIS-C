/*
 * A299758  Largest FDH number of a strict integer partition of n.
 * https://oeis.org/A299758
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = max over strict partitions (s_1>...>s_k) of n-1 of prod
 *            f(s_i), f(s)=A050376(s) (Fermi-Dirac primes); computed by 0/1
 *            knapsack DP
 * Range:     u8 n <= 13, u16 n <= 28, u32 n <= 43, u64 n <= 43, u128 n <= 43,
 *            big any n
 * Validated: partial, pass, 43 terms through n = 43 (2026-11-21)
 * Helpers:   is_prime, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/is_prime.h"
#include "../utils/mem.h"

/* first m Fermi-Dirac primes (1-indexed values in out[0..m-1]), ascending */
static seq_t *fd_primes_first(idx_t m) {
    idx_t P = 2 * m + 10;
    for (;;) {
        size_t cap = 0;
        seq_t *pool = mem_new(seq_t, (size_t)(P + 1) * 2 + 8);
        for (idx_t p = 2; p <= P; p++) {
            if (!is_prime(p)) continue;
            seq_t v = (seq_t)p;
            for (;;) {
                if (v > (seq_t)P) break;
                pool[cap++] = v;
                seq_t nx = v * v;
                if (nx / v != v) break;
                v = nx;
            }
        }
        if ((idx_t)cap >= m) {
            /* insertion sort */
            for (size_t i = 1; i < cap; i++) {
                seq_t key = pool[i];
                size_t j = i;
                while (j > 0 && pool[j - 1] > key) {
                    pool[j] = pool[j - 1];
                    j--;
                }
                pool[j] = key;
            }
            return pool;
        }
        mem_free(pool);
        P *= 2;
    }
}

seq_t a(idx_t n) {
    if (n <= 1) return 1;
    idx_t m = n - 1;
    seq_t *f = fd_primes_first(m);
    seq_t *best = mem_new(seq_t, (size_t)m + 1);
    best[0] = 1;
    for (idx_t s = 1; s <= m; s++) {
        seq_t fs = f[s - 1];
        for (idx_t j = m; j >= s; j--) {
            if (best[j - s] != 0) {
                seq_t c = best[j - s] * fs;
                if (c > best[j]) best[j] = c;
            }
        }
    }
    seq_t r = best[m];
    mem_free(best);
    mem_free(f);
    return r;
}
