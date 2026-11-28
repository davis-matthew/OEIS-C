/*
 * A141567  Bases and exponents in the prime decomposition of n replaced by
 *          nonprimes with these indices.
 * https://oeis.org/A141567
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1)=0; for n>1 with n = Π p_k^e_k, a(n) = Π r(p_k)^(e_k==1 ? 1
 *            : r(e_k)), where r(i)=A141468(i) (i-th term of 0 together with
 *            nonprimes)
 * Range:     u8 n <= 26, u16 n <= 75, u32 n <= 75, u64 n <= 75, u128 n <= 75,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 75 (2026-11-21)
 * Helpers:   is_prime, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/is_prime.h"
#include "../utils/mem.h"

static seq_t *A141468_cache = NULL;
static size_t A141468_size = 0;
static size_t A141468_cap = 0;
static idx_t A141468_next = 1;

static void A141468_ensure(void)
{
    if (A141468_size + 1 <= A141468_cap) return;
    size_t new_cap = A141468_cap == 0 ? 16 : A141468_cap * 2;
    seq_t *tmp = mem_resize(seq_t, A141468_cache, new_cap);
    if (!tmp) abort();
    A141468_cache = tmp;
    A141468_cap = new_cap;
}

static seq_t A141468_a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (A141468_cache == NULL) {
        A141468_ensure();
        A141468_cache[0] = (seq_t)0;
        A141468_size = 1;
        A141468_next = 1;
    }
    while (A141468_size < (size_t)n) {
        if (!is_prime(A141468_next)) {
            A141468_ensure();
            A141468_cache[A141468_size] = (seq_t)A141468_next;
            A141468_size++;
        }
        A141468_next++;
    }
    return A141468_cache[n - 1];
}

static seq_t A141567_pow(seq_t b, seq_t e)
{
    seq_t r = 1;
    while (e > 0) {
        if (e & 1) r *= b;
        e >>= 1;
        if (e > 0) b *= b;
    }
    return r;
}

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)0;
    seq_t result = 1;
    idx_t m = n;
    for (idx_t p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            idx_t e = 0;
            while (m % p == 0) { m /= p; e++; }
            seq_t base = A141468_a(p);
            seq_t ex = (e == 1) ? (seq_t)1 : A141468_a(e);
            result *= A141567_pow(base, ex);
        }
    }
    if (m > 1) {
        result *= A141468_a(m);
    }
    return result;
}
