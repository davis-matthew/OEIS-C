/*
 * A323085  Semiprimes that are the sum of the first k terms of A092190 for
 *          some k.
 * https://oeis.org/A323085
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th semiprime of the form Sum_{i=1..k} A092190(i);
 *            computed by a search over semiprimes
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 100, u64 n <= 100, u128 n <= 100,
 *            big any n
 * Validated: full, pass, 100 terms through n = 100 (2026-11-26)
 * Helpers:   is_prime_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"
#include "../utils/is_prime_u64.h"

static int A323085_semiprime(uint64_t x)
{
    if (x < 4) return 0;
    for (uint64_t d = 2; d * d * d <= x; d += (d == 2 ? 1 : 2)) {
        if (x % d == 0) return is_prime_u64(x / d) ? 1 : 0;
    }
    return is_prime_u64(x) ? 0 : 1;
}

static seq_t *A323085_terms = NULL;
static size_t A323085_count = 0;
static size_t A323085_cap = 0;
static uint64_t A323085_cur = 3;   /* last semiprime candidate examined */
static uint64_t A323085_sum1 = 0;  /* sum of semiprimes */
static uint64_t A323085_sum2 = 0;  /* sum of A092190 terms */

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (A323085_count < (size_t)n) {
        do { ++A323085_cur; } while (!A323085_semiprime(A323085_cur));
        A323085_sum1 += A323085_cur;
        if (A323085_semiprime(A323085_sum1)) {
            A323085_sum2 += A323085_sum1;
            if (A323085_semiprime(A323085_sum2)) {
                if (A323085_count + 1 > A323085_cap) {
                    size_t nc = A323085_cap ? A323085_cap * 2 : 64;
                    A323085_terms = mem_resize(seq_t, A323085_terms, nc);
                    A323085_cap = nc;
                }
                A323085_terms[A323085_count++] = (seq_t)A323085_sum2;
            }
        }
    }
    return A323085_terms[(size_t)n - 1];
}
