/*
 * A168454  Terms of A123239 which are primes in Z(sqrt(2)).
 * https://oeis.org/A168454
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime p, in increasing order, such that p == 3 or 5
 *            (mod 8) (p is prime in Z[sqrt(2)]) and 3^k != 2 (mod p) for all
 *            k >= 0 (p is in A123239); found by search
 * Range:     u8 n <= 17, u16 n <= 51, u32 n <= 51, u64 n <= 51, u128 n <= 51,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 51 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

static bool A168454_isprime(uint64_t n)
{
    if (n < 2) return false;
    if (n % 2 == 0) return n == 2;
    for (uint64_t d = 3; d * d <= n; d += 2)
        if (n % d == 0) return false;
    return true;
}

/* true if 3^k == 2 (mod p) for some k >= 0 */
static bool A168454_reaches_two(uint64_t p)
{
    uint64_t cur = 1;
    for (;;) {
        if (cur == 2 % p) return true;
        cur = cur * 3 % p;
        if (cur == 1 || cur == 0) return false;
    }
}

static uint64_t *A168454_terms = NULL;
static size_t A168454_len = 0, A168454_cap = 0;
static uint64_t A168454_next = 3;

seq_t a(idx_t n)
{
    while (A168454_len < (size_t)n) {
        uint64_t p = A168454_next;
        A168454_next += 2;
        uint64_t r = p % 8;
        if (r != 3 && r != 5) continue;
        if (!A168454_isprime(p)) continue;
        if (A168454_reaches_two(p)) continue;
        if (A168454_len == A168454_cap) {
            size_t nc = A168454_cap ? A168454_cap * 2 : 64;
            uint64_t *t = (uint64_t *)realloc(A168454_terms, nc * sizeof(uint64_t));
            if (!t) exit(1);
            A168454_terms = t;
            A168454_cap = nc;
        }
        A168454_terms[A168454_len++] = p;
    }
    return (seq_t)A168454_terms[n - 1];
}
