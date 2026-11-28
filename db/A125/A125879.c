/*
 * A125879  Records in A066674.
 * https://oeis.org/A125879
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th record of A066674, where A066674(m) = least prime q
 *            == 1 (mod prime(m)); computed by scanning primes and tracking
 *            running maximum
 * Range:     u8 n <= 7, u16 n <= 23, u32 n <= 110, u64 n <= 110,
 *            u128 n <= 110, big any n
 * Validated: full, pass, 110 terms through n = 110 (2026-11-26)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

#define A125879_CAP 4096

static uint64_t A125879_rec[A125879_CAP];
static unsigned A125879_cnt = 0;
static uint64_t A125879_p = 1;      /* last prime examined */
static uint64_t A125879_max = 0;

static uint64_t A125879_least(uint64_t p)
{
    uint64_t k = 1;
    for (;;) {
        uint64_t m = k * p + 1;
        if (is_prime_u64(m)) return m;
        ++k;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (n > A125879_CAP) return 0;
    while (A125879_cnt < n) {
        uint64_t p = A125879_p + 1;
        if (p > 2 && (p & 1) == 0) ++p;
        while (!is_prime_u64(p)) p += 2;
        A125879_p = p;
        uint64_t v = A125879_least(p);
        if (v > A125879_max) {
            A125879_max = v;
            A125879_rec[A125879_cnt++] = v;
        }
    }
    return (seq_t)A125879_rec[n - 1];
}
