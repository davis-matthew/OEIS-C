/*
 * A103797  Indices of n such that A019565(n)-1 is prime.
 * https://oeis.org/A103797
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   search: a(n) = n-th m >= 1 (counting from 0) such that
 *            A019565(m) - 1 is prime, where A019565(m) = Product_{k : bit k
 *            of m set} prime(k+1)
 * Range:     u8 n <= 5, u16 n <= 23, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 58 terms through n = 57 (2026-11-21)
 * Helpers:   is_prime_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime_seq.h"

static uint32_t A103797_pr[64];
static int A103797_pr_ready = 0;

static void A103797_init_primes(void)
{
    int cnt = 0;
    uint32_t c = 2;
    while (cnt < 64) {
        bool ok = true;
        for (int i = 0; i < cnt; ++i) {
            uint32_t p = A103797_pr[i];
            if (p * p > c) break;
            if (c % p == 0) { ok = false; break; }
        }
        if (ok) A103797_pr[cnt++] = c;
        ++c;
    }
    A103797_pr_ready = 1;
}

static seq_t A103797_A019565(idx_t m)
{
    seq_t result = 1;
    idx_t bit = 0;
    while (m != 0) {
        if (m & 1ULL) result *= (seq_t)A103797_pr[bit];
        m >>= 1;
        ++bit;
    }
    return result;
}

seq_t a(idx_t n)
{
    if (!A103797_pr_ready) A103797_init_primes();
    idx_t m = 0;
    idx_t count = 0;
    for (;;) {
        ++m;
        seq_t v = A103797_A019565(m) - 1;
        if (is_prime_seq(v)) {
            if (count == n) return (seq_t)m;
            ++count;
        }
    }
}
