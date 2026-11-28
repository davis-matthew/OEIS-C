/*
 * A156333  Odd nonprimes q=A141468(j) such that largest digit(j)+largest
 *          digit(q) is a prime.
 * https://oeis.org/A156333
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, less
 * Formula:   a(n) = n-th odd nonprime q = A141468(j), j = q - pi(q) + 1, with
 *            maxdigit(j) + maxdigit(q) prime; found by a running scan
 * Range:     u8 n <= 24, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 54 (2026-11-21)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime.h"

static uint64_t *A156333_terms = NULL;
static size_t A156333_cnt = 0, A156333_cap = 0;
static uint64_t A156333_q = 0;      /* last q scanned */
static uint64_t A156333_np = 0;     /* nonprimes >= 1 scanned so far */

static int A156333_maxdig(uint64_t x)
{
    int m = 0;
    while (x) { int d = (int)(x % 10); if (d > m) m = d; x /= 10; }
    return m;
}

static bool A156333_small_prime(int s)
{
    return s == 2 || s == 3 || s == 5 || s == 7 || s == 11 || s == 13 || s == 17;
}

seq_t a(idx_t n)
{
    while (A156333_cnt < (size_t)n) {
        A156333_q++;
        uint64_t q = A156333_q;
        bool pr = (q >= 2) && is_prime((idx_t)q);
        if (pr) continue;
        A156333_np++;
        if ((q & 1) == 0) continue;
        uint64_t j = A156333_np + 1; /* A141468(j) = q, with A141468(1)=0 */
        if (A156333_small_prime(A156333_maxdig(j) + A156333_maxdig(q))) {
            if (A156333_cnt == A156333_cap) {
                A156333_cap = A156333_cap ? A156333_cap * 2 : 64;
                A156333_terms = (uint64_t *)realloc(A156333_terms, A156333_cap * sizeof(uint64_t));
                if (!A156333_terms) abort();
            }
            A156333_terms[A156333_cnt++] = q;
        }
    }
    return (seq_t)A156333_terms[n - 1];
}
