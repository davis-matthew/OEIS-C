/*
 * A336648  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A336476(i) = A336476(j), for all i, j >= 1.
 * https://oeis.org/A336648
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth transform of A336476, where A336476(n)
 *            = gcd(m*d(m), sigma(m)) with m = odd part of n. Computed by
 *            scanning odd k and numbering distinct values in order of first
 *            occurrence
 * Range:     u8 n <= 44, u16 n <= 3464, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   factor_u64, gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/gcd.h"
#include "../utils/factor_u64.h"
#include "../utils/mem.h"

static seq_t A336476_f(uint64_t m) {
    while ((m & 1) == 0) m >>= 1;

    uint64_t primes[64];
    uint64_t exps[64];
    size_t cnt = 0;
    factor_u64(m, primes, exps, &cnt);

    seq_t sig = 1;
    seq_t nd = 1;
    for (size_t i = 0; i < cnt; ++i) {
        seq_t p = (seq_t)primes[i];
        seq_t term = 1, s = 1;
        for (uint64_t k = 0; k < exps[i]; ++k) {
            term = term * p;
            s = s + term;
        }
        sig = sig * s;
        nd = nd * (seq_t)(exps[i] + 1);
    }
    nd = nd * (seq_t)m;
    return gcd(nd, sig);
}

seq_t a(idx_t n) {
    uint64_t m = (uint64_t)n;
    while ((m & 1) == 0) m >>= 1;

    seq_t target = A336476_f(m);

    size_t cap = 64, cnt = 0;
    seq_t *vals = mem_new(seq_t, cap);

    seq_t result = 0;
    for (uint64_t k = 1; k <= m; k += 2) {
        seq_t v = A336476_f(k);
        size_t found = 0;
        for (size_t i = 0; i < cnt; ++i) {
            if (vals[i] == v) { found = i + 1; break; }
        }
        if (!found) {
            if (cnt == cap) {
                cap *= 2;
                vals = mem_resize(seq_t, vals, cap);
            }
            vals[cnt++] = v;
            found = cnt;
        }
        if (v == target) {
            result = (seq_t)found;
            break;
        }
    }
    mem_free(vals);
    return result;
}
