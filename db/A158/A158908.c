/*
 * A158908  First differences of A061238.
 * https://oeis.org/A158908
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, less
 * Formula:   a(n) = A061238(n+1) - A061238(n), where A061238 = primes == 2
 *            (mod 9); computed by search over 11+18k
 * Range:     u8 n <= 71, u16 n <= 71, u32 n <= 71, u64 n <= 71, u128 n <= 71,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 71 (2026-11-21)
 * Helpers:   is_prime, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include "../utils/is_prime.h"
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    static seq_t *pr = NULL;
    static size_t cnt = 0, cap = 0;
    static idx_t cand = 11;

    if (n == 0) return (seq_t)0;

    if (cap == 0) {
        cap = 64;
        pr = mem_new(seq_t, cap);
        pr[0] = (seq_t)2;
        cnt = 1;
    }

    while (cnt <= (size_t)n) {
        if (is_prime(cand)) {
            if (cnt >= cap) {
                cap *= 2;
                pr = mem_resize(seq_t, pr, cap);
            }
            pr[cnt++] = (seq_t)cand;
        }
        cand += 18;
    }

    return pr[(size_t)n] - pr[(size_t)n - 1];
}
