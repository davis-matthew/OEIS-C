/*
 * A103383  Primes in A103373.
 * https://oeis.org/A103383
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = n-th distinct prime among the terms of A103373, where
 *            A103373(k) = A103373(k-5) + A103373(k-6), A103373(1..6) = 1. The
 *            code generates A103373 and tests each new value for primality
 * Range:     u8 n <= 9, u16 n <= 21, u32 n <= 25, u64 n <= 30, u128 n <= 30,
 *            big any n
 * Validated: partial, pass, 30 terms through n = 30 (2026-11-21)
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
    static seq_t *found = NULL;
    static idx_t cnt = 0;
    static idx_t cap = 0;
    static seq_t w[6];
    static bool init = false;

    if (n < 1)
        return (seq_t)0;
    if (!init) {
        for (int i = 0; i < 6; i++)
            w[i] = (seq_t)1;
        init = true;
    }
    while (cnt < n) {
        seq_t nx = w[0] + w[1];
        for (int i = 0; i < 5; i++)
            w[i] = w[i + 1];
        w[5] = nx;
        if (cnt > 0 && found[cnt - 1] == nx)
            continue;               /* A103373 repeats values; keep distinct */
        if (is_prime_seq(nx)) {
            if (cnt >= cap) {
                idx_t ncap = cap ? cap * 2 : 64;
                found = mem_resize(seq_t, found, ncap);
                cap = ncap;
            }
            found[cnt++] = nx;
        }
    }
    return found[n - 1];
}
