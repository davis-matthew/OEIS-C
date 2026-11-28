/*
 * A259186  Primes in A259184.
 * https://oeis.org/A259186
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = A259184(A259185(n)), where A259184(m) = 1 - sigma(m) +
 *            sigma(m)^2 and A259185 lists m with that value prime; found by a
 *            lazy search over m, in order
 * Range:     u8 n <= 6, u16 n <= 45, u32 n <= 1737, u64 n <= 1737,
 *            u128 n <= 1737, big any n
 * Validated: full, pass, 1737 terms through n = 1737 (2026-11-26)
 * Helpers:   is_prime_seq, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"
#include "../utils/is_prime_seq.h"

static seq_t A259186_sigma_of(idx_t n)
{
    seq_t sum = (seq_t)0;
    for (idx_t d = 1; d * d <= n; ++d) {
        if (n % d == 0) {
            sum += (seq_t)d;
            idx_t d2 = n / d;
            if (d2 != d)
                sum += (seq_t)d2;
        }
    }
    return sum;
}

static seq_t *A259186_cache = NULL;
static size_t A259186_size = 0;
static size_t A259186_cap = 0;
static idx_t A259186_checked = 0;

static void A259186_extend(size_t target)
{
    while (A259186_size < target) {
        ++A259186_checked;
        seq_t s = A259186_sigma_of(A259186_checked);
        seq_t val = s * s;
        val -= s;
        val += 1;
        if (is_prime_seq(val)) {
            if (A259186_size == A259186_cap) {
                size_t nc = A259186_cap ? A259186_cap * 2 : 16;
                seq_t *tmp = mem_resize(seq_t, A259186_cache, nc);
                if (!tmp) abort();
                A259186_cache = tmp;
                A259186_cap = nc;
            }
            A259186_cache[A259186_size++] = val;
        }
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (A259186_size < (size_t)n) A259186_extend((size_t)n);
    return A259186_cache[n - 1];
}
