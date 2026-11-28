/*
 * A302029  Inverse permutation of A207901: a(n) = A006068(A052331(n)).
 * https://oeis.org/A302029
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A006068(A052331(n)), where A052331 is the Fermi-Dirac
 *            binary encoding and A006068 is the inverse Gray code (n XOR n/2
 *            XOR n/4 ...)
 * Range:     u8 n <= 15, u16 n <= 40, u32 n <= 102, u64 n <= 262,
 *            u128 n <= 640, big any n
 * Validated: full, pass, 4096 terms through n = 4096 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdbool.h>
#include "../utils/mem.h"

/* Set bit number pos in x (stops safely if it would overflow a fixed-width type). */
static seq_t A302029_bit(unsigned pos)
{
    seq_t b = 1;
    for (unsigned i = 0; i < pos; ++i) {
        b <<= 1;
        if (b == 0) return 0; /* beyond the type's width */
    }
    return b;
}

/* A052331(n) */
static seq_t A302029_fd(idx_t n)
{
    seq_t m = 0;
    if (n <= 1) return m;
    uint32_t *rank = (uint32_t *)calloc((size_t)n + 1, sizeof(uint32_t));
    uint8_t *comp = (uint8_t *)calloc((size_t)n + 1, 1);
    for (uint64_t p = 2; p <= n; ++p) {
        if (comp[p]) continue;
        for (uint64_t j = p * p; j <= n; j += p) comp[j] = 1;
        uint64_t v = p;
        while (1) {
            rank[v] = 1;
            if (v > n / v) break;
            v = v * v;
        }
    }
    for (uint64_t i = 1; i <= n; ++i) rank[i] += rank[i - 1];

    uint64_t t = n;
    for (uint64_t p = 2; p * p <= t; ++p) {
        if (t % p) continue;
        uint64_t e = 0;
        while (t % p == 0) { t /= p; ++e; }
        uint64_t val = p;
        while (e) {
            if (e & 1) m += A302029_bit(rank[val] - 1);
            e >>= 1;
            if (e) val = val * val;
        }
    }
    if (t > 1) m += A302029_bit(rank[t] - 1);
    free(rank);
    free(comp);
    return m;
}

seq_t a(idx_t n)
{
    seq_t m = A302029_fd(n);
    seq_t result = m, sh = m;
    while (sh > 0) {
        sh >>= 1;
        result ^= sh;
    }
    return result;
}
