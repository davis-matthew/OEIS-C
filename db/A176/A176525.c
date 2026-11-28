/*
 * A176525  Fermi-Dirac semiprimes: products of two distinct terms of A050376.
 * https://oeis.org/A176525
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th number m whose prime exponents have total binary
 *            popcount exactly 2 (products of two distinct Fermi-Dirac
 *            primes); found by incremental search with trial-division
 *            factoring
 * Range:     u8 n <= 125, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *fd2_cache = NULL;
static size_t fd2_size = 0, fd2_cap = 0;
static seq_t fd2_next = 1;

static bool fd2_test(seq_t m) {
    int total = 0;
    int e = 0;
    while (m % 2 == 0) { m /= 2; e++; }
    while (e) { total += e & 1; e >>= 1; }
    if (total > 2) return false;
    for (seq_t d = 3; d * d <= m; d += 2) {
        if (m % d == 0) {
            e = 0;
            while (m % d == 0) { m /= d; e++; }
            while (e) { total += e & 1; e >>= 1; }
            if (total > 2) return false;
        }
    }
    if (m > 1) total++;
    return total == 2;
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    size_t need = (size_t)n;
    if (fd2_cap < need) {
        size_t nc = fd2_cap ? fd2_cap : 64;
        while (nc < need) nc *= 2;
        if (!fd2_cache) fd2_cache = mem_new(seq_t, nc);
        else fd2_cache = mem_resize(seq_t, fd2_cache, nc);
        fd2_cap = nc;
    }
    while (fd2_size < need) {
        fd2_next++;
        if (fd2_test(fd2_next)) fd2_cache[fd2_size++] = fd2_next;
    }
    return fd2_cache[need - 1];
}
