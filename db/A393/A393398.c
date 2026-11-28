/*
 * A393398  Positions of primes in A391972.
 * https://oeis.org/A393398
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position k of the n-th prime term in A391972, found by
 *            direct generation of A391972 (A391972(1)=1; A391972(k)=1 if
 *            A391972(k-1) is prime, else A391972(k-1)+k-r, r = number of 1's
 *            among A391972(1..k-1))
 * Range:     u8 n <= 24, u16 n <= 2358, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   is_prime_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"
#include "../utils/is_prime_u64.h"

seq_t a(idx_t n)
{
    static idx_t *pos = NULL;
    static size_t cnt = 0, cap = 0;
    static uint64_t i = 1, ones = 1;
    static uint64_t prev = 1;
    static bool prevprime = false;

    if (n == 0) return (seq_t)0;

    while ((idx_t)cnt < n) {
        i++;
        if (prevprime) {
            prev = 1;
            ones++;
            prevprime = false;
        } else {
            prev = prev + (i - ones);
            if (is_prime_u64(prev)) {
                prevprime = true;
                if (cnt == cap) {
                    size_t nc = cap ? cap * 2 : 256;
                    idx_t *tmp = mem_resize(idx_t, pos, nc);
                    if (!tmp) abort();
                    pos = tmp;
                    cap = nc;
                }
                pos[cnt++] = (idx_t)i;
            }
        }
    }
    return (seq_t)pos[(size_t)n - 1];
}
