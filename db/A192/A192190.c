/*
 * A192190  Degree of A192189(n) (polynomial-like numbers) in term of number
 *          derivatives: number of A003415-iterations up to reaching 0.
 * https://oeis.org/A192190
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of A003415-iterations from m = A192189(n) until
 *            reaching 1 (search over polynomial-like numbers, then iterate
 *            the arithmetic derivative)
 * Range:     u8 n <= 71, u16 n <= 95, u32 n <= 95, u64 n <= 95, u128 n <= 95,
 *            big any n
 * Validated: partial, pass, 95 terms through n = 95 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "../utils/mem.h"

#define PRIME_LIMIT 1000000
#define PRIME_CAP   200000

static uint64_t A192190_primes[PRIME_CAP];
static size_t   A192190_prime_cnt = 0;
static bool     A192190_primes_init = false;

static void A192190_init_primes(void)
{
    if (A192190_primes_init) return;
    bool *is_p = (bool*)malloc(PRIME_LIMIT + 1);
    if (!is_p) exit(1);
    memset(is_p, 1, PRIME_LIMIT + 1);
    is_p[0] = is_p[1] = 0;
    for (size_t i = 2; i * i <= PRIME_LIMIT; ++i)
        if (is_p[i])
            for (size_t j = i * i; j <= PRIME_LIMIT; j += i) is_p[j] = 0;
    for (size_t i = 2; i <= PRIME_LIMIT && A192190_prime_cnt < PRIME_CAP; ++i)
        if (is_p[i]) A192190_primes[A192190_prime_cnt++] = i;
    free(is_p);
    A192190_primes_init = true;
}

static seq_t A192190_derivative(seq_t n)
{
    if (n <= 1) return 0;
    seq_t res = 0;
    seq_t temp = n;
    for (size_t i = 0; i < A192190_prime_cnt && (seq_t)A192190_primes[i] * (seq_t)A192190_primes[i] <= temp; ++i) {
        seq_t p = (seq_t)A192190_primes[i];
        if (temp % p == 0) {
            unsigned long long e = 0;
            while (temp % p == 0) { temp /= p; ++e; }
            res += (n / p) * (seq_t)e;
        }
    }
    if (temp > 1) res += n / temp;
    return res;
}

static bool A192190_is_poly_like(seq_t n)
{
    if (n <= 1) return true;
    seq_t m = n;
    while (m > 1) {
        seq_t next = A192190_derivative(m);
        if (next >= m) return false;
        m = next;
    }
    return true;
}

static seq_t *A192190_vals = NULL;
static idx_t  A192190_len = 0;
static idx_t  A192190_cap = 0;
static seq_t  A192190_next = 1;

static void A192190_ensure(idx_t needed)
{
    if (needed <= A192190_cap) return;
    idx_t nc = A192190_cap == 0 ? 16 : A192190_cap * 2;
    if (nc < needed) nc = needed * 2;
    seq_t *tmp = mem_resize(seq_t, A192190_vals, nc);
    if (!tmp) exit(1);
    A192190_vals = tmp;
    A192190_cap = nc;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    A192190_init_primes();
    while (A192190_len < n) {
        if (A192190_is_poly_like(A192190_next)) {
            A192190_ensure(A192190_len + 1);
            A192190_vals[A192190_len++] = A192190_next;
        }
        ++A192190_next;
    }
    seq_t m = A192190_vals[n - 1];
    seq_t cnt = 0;
    while (m > 1) {
        m = A192190_derivative(m);
        ++cnt;
    }
    return cnt;
}
