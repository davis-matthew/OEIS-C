/*
 * A110094  Startorial primes.
 * https://oeis.org/A110094
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, easy, nonn
 * Formula:   search: walk the startorials s(k) = Product_{i=1..k} A000030(i)
 *            (A109834) in increasing k; for each distinct value test s-1 and
 *            s+1 for primality and collect the primes in increasing order
 * Range:     u8 n <= 5, u16 n <= 7, u32 n <= 13, u64 n <= 20, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 20 (2026-11-21)
 * Helpers:   is_prime_seq, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"
#include "../utils/is_prime_seq.h"

static idx_t A110094_first_digit(idx_t x)
{
    while (x >= 10)
        x /= 10;
    return x;
}

seq_t a(idx_t n)
{
    static seq_t *terms = NULL;
    static idx_t cnt = 0, cap = 0;
    static idx_t k = 1;
    static seq_t p = 1, prev = 0;
    static bool done = false;

    if (n < 1)
        return (seq_t)0;
    if (terms == NULL) {
        cap = 64;
        terms = mem_new(seq_t, cap);
        if (!terms)
            return (seq_t)0;
    }
    while (cnt < n && !done) {
        if (p != prev) {
            seq_t cand[2];
            int i;
            cand[0] = p - 1;
            cand[1] = p + 1;
            for (i = 0; i < 2; i++) {
                if (cand[i] < 2)
                    continue;
                if (i == 1 && cand[1] < p)   /* p + 1 wrapped around */
                    continue;
                if (cnt > 0 && !(terms[cnt - 1] < cand[i]))
                    continue;
                if (is_prime_seq(cand[i])) {
                    if (cnt >= cap) {
                        seq_t *t = mem_resize(seq_t, terms, cap * 2);
                        if (!t) return (seq_t)0;
                        terms = t;
                        cap *= 2;
                    }
                    terms[cnt++] = cand[i];
                }
            }
            prev = p;
        }
        k++;
        {
            seq_t d = (seq_t)A110094_first_digit(k);
            seq_t np = p * d;
            if (np / d != p) {
                done = true;
            } else {
                p = np;
            }
        }
    }
    if (n > cnt)
        return (seq_t)0;
    return terms[n - 1];
}
