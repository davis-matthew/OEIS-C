/*
 * A154506  Primes of the form concatenation(A141468(k), k).
 * https://oeis.org/A154506
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   search k = 1, 2, 3, ... and keep each prime of the form
 *            concat(A141468(k), k) = A141468(k)*10^len(k) + k, where len(k)
 *            is the number of decimal digits of k
 * Range:     u8 n <= 3, u16 n <= 13, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   is_prime, is_prime_seq, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/is_prime.h"
#include "../utils/is_prime_seq.h"
#include "../utils/mem.h"

static seq_t *A154506_terms = NULL;
static size_t A154506_cnt = 0;
static size_t A154506_cap = 0;
static idx_t A154506_k = 0;      /* last k processed */
static idx_t A154506_c = 0;      /* last nonprime used (k >= 2) */

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    while (A154506_cnt < (size_t)n) {
        idx_t k = ++A154506_k;
        idx_t A;
        if (k == 1) {
            A = 0;
        } else {
            idx_t c = A154506_c + 1;
            while (is_prime(c)) c++;
            A154506_c = c;
            A = c;
        }
        /* number of decimal digits of k, computed in idx_t */
        int d = 0;
        idx_t t = k;
        while (t > 0) { d++; t /= 10; }
        seq_t val = (seq_t)A;
        for (int i = 0; i < d; i++) val *= 10;
        val += (seq_t)k;
        if (val > 1 && is_prime_seq(val)) {
            if (A154506_cnt + 1 > A154506_cap) {
                size_t nc = A154506_cap ? A154506_cap * 2 : 64;
                seq_t *tp = mem_resize(seq_t, A154506_terms, nc);
                if (!tp) abort();
                A154506_terms = tp;
                A154506_cap = nc;
            }
            A154506_terms[A154506_cnt++] = val;
        }
    }
    return A154506_terms[n - 1];
}
