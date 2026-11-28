/*
 * A072468  Leading diagonal of triangle in A072467.
 * https://oeis.org/A072468
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = last (n-th) term of row n of A072467; found by searching
 *            upward for primes p == 1 (mod n) beyond the previous row's last
 *            term
 * Range:     u8 n <= 6, u16 n <= 30, u32 n <= 38, u64 n <= 38, u128 n <= 38,
 *            big any n
 * Validated: partial, pass, 38 terms through n = 38 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

static uint64_t *A072468_ends = NULL;
static size_t A072468_cnt = 0;
static size_t A072468_cap = 0;
static uint64_t A072468_last = 1;

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (A072468_cnt < (size_t)n) {
        uint64_t r = (uint64_t)A072468_cnt + 1;
        uint64_t s = A072468_last + 1;
        uint64_t rem = s % r;
        uint64_t target = 1 % r;
        s += (target + r - rem) % r;
        uint64_t found = 0;
        uint64_t p = s;
        while (found < r) {
            if (is_prime_u64(p)) {
                ++found;
                A072468_last = p;
            }
            p += r;
        }
        if (A072468_cnt == A072468_cap) {
            size_t nc = A072468_cap ? A072468_cap * 2 : 64;
            A072468_ends = (uint64_t *)realloc(A072468_ends, nc * sizeof(uint64_t));
            A072468_cap = nc;
        }
        A072468_ends[A072468_cnt++] = A072468_last;
    }
    return (seq_t)A072468_ends[n - 1];
}
