/*
 * A205703  (prime(k)-prime(j))/7, where the pairs (k,j) are given by A205698
 *          and A205699.
 * https://oeis.org/A205703
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (prime(k)-prime(j))/7 over pairs j<k with prime(k) ==
 *            prime(j) (mod 7), ordered by k then j (A205698, A205699);
 *            computed by direct enumeration
 * Range:     u8 n <= 80, u16 n <= 80, u32 n <= 80, u64 n <= 80, u128 n <= 80,
 *            big any n
 * Validated: partial, pass, 80 terms through n = 80 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>

static bool A205703_isp(uint64_t x)
{
    if (x < 2) return false;
    if (x % 2 == 0) return x == 2;
    for (uint64_t d = 3; d * d <= x; d += 2)
        if (x % d == 0) return false;
    return true;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    size_t cap = 64, len = 0;
    uint64_t *pr = (uint64_t *)malloc(cap * sizeof(uint64_t));
    if (!pr) abort();
    uint64_t remaining = (uint64_t)n;
    uint64_t c = 1;
    seq_t result = 0;
    for (;;) {
        do { c++; } while (!A205703_isp(c));
        for (size_t j = 0; j < len; j++) {
            if (pr[j] % 7 == c % 7) {
                remaining--;
                if (remaining == 0) {
                    result = (seq_t)((c - pr[j]) / 7);
                    free(pr);
                    return result;
                }
            }
        }
        if (len == cap) {
            cap *= 2;
            pr = (uint64_t *)realloc(pr, cap * sizeof(uint64_t));
            if (!pr) abort();
        }
        pr[len++] = c;
    }
}
