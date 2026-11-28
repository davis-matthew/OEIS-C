/*
 * A175228  Remaining sequence of step 3 of sieve from A175227.
 * https://oeis.org/A175228
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1)=1; for n>=2, a(n) = c(2n-3) where c(k) is the k-th
 *            composite number (c(1)=4); computed by a sieve of Eratosthenes
 *            (step 3 of the A175227 sieve keeps the odd-position nonprimes
 *            >2)
 * Range:     u8 n <= 39, u16 n <= 39, u32 n <= 39, u64 n <= 39, u128 n <= 39,
 *            big any n
 * Validated: partial, pass, 39 terms through n = 39 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static unsigned char *A175228_flags = NULL; /* 1 = composite */
static size_t A175228_limit = 0;

static void A175228_build(size_t limit)
{
    unsigned char *f = (unsigned char *)calloc(limit + 1, 1);
    if (!f) return;
    for (size_t i = 2; i * i <= limit; ++i) {
        if (!f[i]) {
            for (size_t j = i * i; j <= limit; j += i) f[j] = 1;
        }
    }
    if (A175228_flags) free(A175228_flags);
    A175228_flags = f;
    A175228_limit = limit;
}

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)1;
    size_t m = (size_t)(2 * n - 3);
    for (;;) {
        if (A175228_limit == 0) A175228_build(2 * m + 100);
        else {
            size_t cnt = 0;
            for (size_t i = 4; i <= A175228_limit; ++i) {
                if (A175228_flags[i]) {
                    if (++cnt == m) return (seq_t)i;
                }
            }
            A175228_build(A175228_limit * 2);
        }
        if (!A175228_flags) { A175228_limit = 0; return (seq_t)0; }
        if (A175228_limit == 2 * m + 100 && A175228_flags) {
            size_t cnt = 0;
            for (size_t i = 4; i <= A175228_limit; ++i) {
                if (A175228_flags[i]) {
                    if (++cnt == m) return (seq_t)i;
                }
            }
            A175228_build(A175228_limit * 2);
        }
    }
}
