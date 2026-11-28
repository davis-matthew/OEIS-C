/*
 * A175483  a(n) = larger prime factor of A175461(n).
 * https://oeis.org/A175483
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = larger prime factor of A175461(n), where A175461 lists
 *            the semiprimes of the form 8k+5; computed by a search over 8k+5
 *            with trial division, cached
 * Range:     u8 n <= 38, u16 n <= 62, u32 n <= 62, u64 n <= 62, u128 n <= 62,
 *            big any n
 * Validated: partial, pass, 62 terms through n = 62 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>

static uint64_t *A175483_cache = NULL;
static size_t A175483_cnt = 0;
static size_t A175483_cap = 0;
static uint64_t A175483_next = 5;

static int A175483_isprime(uint64_t m)
{
    if (m < 2) return 0;
    for (uint64_t d = 2; d * d <= m; d++)
        if (m % d == 0) return 0;
    return 1;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    while (A175483_cnt < (size_t)n) {
        uint64_t m = A175483_next;
        A175483_next += 8;
        uint64_t p = 0;
        for (uint64_t d = 2; d * d <= m; d++) {
            if (m % d == 0) { p = d; break; }
        }
        if (p == 0) continue;
        uint64_t q = m / p;
        if (!A175483_isprime(q)) continue;
        if (A175483_cnt == A175483_cap) {
            A175483_cap = A175483_cap ? A175483_cap * 2 : 1024;
            A175483_cache = (uint64_t *)realloc(A175483_cache, A175483_cap * sizeof(uint64_t));
        }
        A175483_cache[A175483_cnt++] = (q > p) ? q : p;
    }
    return (seq_t)A175483_cache[n - 1];
}
