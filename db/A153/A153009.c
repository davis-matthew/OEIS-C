/*
 * A153009  Primes in toothpick sequence A153006.
 * https://oeis.org/A153009
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search -- compute A153006(m) from G(x) = x*(1+x)/(1-x) *
 *            Prod_{k>=1} (1 + x^(2^k-1) + 2*x^(2^k)) and list the prime
 *            values in increasing order
 * Range:     u8 n <= 5, u16 n <= 34, u32 n <= 34, u64 n <= 34, u128 n <= 34,
 *            big any n
 * Validated: partial, pass, 34 terms through n = 34 (2026-11-21)
 * Helpers:   is_prime_seq, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"
#include "../utils/is_prime_seq.h"

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    size_t D = 64;
    for (;;) {
        size_t sz = D + 1;
        seq_t *c = mem_new(seq_t, sz);
        if (!c) return 0;
        c[0] = 1;
        for (size_t i = 1; i < sz; ++i) c[i] = 2;   /* (1+x)/(1-x) */
        for (size_t k = 1; ; ++k) {
            size_t s2 = (size_t)1 << k;
            size_t s1 = s2 - 1;
            if (s1 > D) break;
            for (size_t i = D + 1; i-- > s1; ) {
                seq_t add = c[i - s1];
                if (i >= s2) add += (seq_t)2 * c[i - s2];
                c[i] += add;
            }
        }
        /* G coefficient m is c[m-1]; scan increasing terms for primes */
        idx_t cnt = 0;
        seq_t prev = 0;
        seq_t res = 0;
        bool found = false;
        bool wrapped = false;
        for (size_t i = 0; i < sz; ++i) {
            seq_t v = c[i];
            if (v < prev) { wrapped = true; break; }   /* overflow wrap */
            if (v == prev) continue;
            prev = v;
            if (v > 1 && is_prime_seq(v)) {
                ++cnt;
                if (cnt == n) { res = v; found = true; break; }
            }
        }
        mem_free(c);
        if (found) return res;
        if (wrapped) return 0;
        if (D >= ((size_t)1 << 22)) return 0;
        D *= 2;
    }
}
