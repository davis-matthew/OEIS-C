/*
 * A205559  Positions of multiples of 3 in A204890 (differences of primes).
 * https://oeis.org/A205559
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th multiple of 3 in A204890 (p_j - p_i,
 *            1<=i<j, ordered by j then i); found by scanning
 * Range:     u8 n <= 60, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 60 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>

static uint32_t A205559_get_prime(idx_t k)
{
    static uint32_t *pr = NULL;
    static size_t sz = 0;
    static size_t cap = 0;
    static uint32_t cand = 3;

    if (cap == 0) {
        cap = 8;
        pr = (uint32_t *)realloc(pr, cap * sizeof(uint32_t));
        if (!pr) abort();
    }
    while (sz < (size_t)k) {
        if (sz == 0) { pr[sz++] = 2; continue; }
        uint32_t p = cand;
        bool ok = true;
        for (size_t i = 0; i < sz; ++i) {
            uint32_t prime = pr[i];
            if ((uint64_t)prime * prime > (uint64_t)p) break;
            if (p % prime == 0) { ok = false; break; }
        }
        if (!ok) { cand += 2; continue; }
        if (sz == cap) {
            cap <<= 1;
            pr = (uint32_t *)realloc(pr, cap * sizeof(uint32_t));
            if (!pr) abort();
        }
        pr[sz++] = p;
        cand = p + 2;
    }
    return pr[(size_t)k - 1];
}

seq_t a(idx_t n)
{
    static idx_t *found = NULL;
    static size_t cnt = 0, cap = 0;
    static idx_t j = 2, i = 1, pos = 0;

    if (n == 0) return (seq_t)0;
    while (cnt < (size_t)n) {
        pos++;
        uint32_t pj = A205559_get_prime(j);
        uint32_t pi = A205559_get_prime(i);
        if ((pj - pi) % 3 == 0) {
            if (cnt == cap) {
                cap = cap ? cap * 2 : 64;
                found = (idx_t *)realloc(found, cap * sizeof(idx_t));
                if (!found) abort();
            }
            found[cnt++] = pos;
        }
        i++;
        if (i >= j) { j++; i = 1; }
    }
    return (seq_t)found[(size_t)n - 1];
}
