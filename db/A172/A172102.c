/*
 * A172102  Primes in A118482.
 * https://oeis.org/A172102
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = n-th prime among the partial sums 1 + Sum_{k<=m} c_k of
 *            the Chen primes c_k (A118482); found by incremental sieve/search
 * Range:     u8 n <= 6, u16 n <= 18, u32 n <= 36, u64 n <= 36, u128 n <= 36,
 *            big any n
 * Validated: partial, pass, 36 terms through n = 36 (2026-11-21)
 * Helpers:   build_primes_upto, is_prime_seq, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/build_primes_upto.h"
#include "../utils/is_prime_seq.h"
#include "../utils/mem.h"

static seq_t *A172102_terms = NULL;
static size_t A172102_cnt = 0;
static size_t A172102_cap = 0;
static seq_t A172102_sum = 1;

static uint64_t *A172102_pl = NULL;
static size_t A172102_pc = 0;
static size_t A172102_pi = 0;
static idx_t A172102_lim = 100000;
static bool A172102_init = false;

static bool A172102_semiprime(uint64_t n)
{
    if (n < 4) return false;
    int count = 0;
    for (size_t i = 0; i < A172102_pc; ++i) {
        uint64_t p = A172102_pl[i];
        if (p * p > n) break;
        while (n % p == 0) {
            ++count;
            n /= p;
            if (count > 2) return false;
        }
    }
    if (n > 1) ++count;
    return count == 2;
}

static bool A172102_chen(uint64_t p)
{
    uint64_t q = p + 2;
    if (is_prime_seq((seq_t)q)) return true;
    return A172102_semiprime(q);
}

seq_t a(idx_t n)
{
    if (!A172102_init) {
        build_primes_upto(A172102_lim, &A172102_pl, &A172102_pc);
        A172102_init = true;
    }
    while (A172102_cnt < (size_t)n) {
        if (A172102_pi == A172102_pc) {
            A172102_lim *= 2;
            free(A172102_pl);
            build_primes_upto(A172102_lim, &A172102_pl, &A172102_pc);
        }
        uint64_t p = A172102_pl[A172102_pi++];
        if (A172102_chen(p)) {
            A172102_sum += (seq_t)p;
            if (is_prime_seq(A172102_sum)) {
                if (A172102_cnt == A172102_cap) {
                    size_t nc = A172102_cap ? A172102_cap * 2 : 64;
                    seq_t *t = mem_resize(seq_t, A172102_terms, nc);
                    if (!t) exit(EXIT_FAILURE);
                    A172102_terms = t;
                    A172102_cap = nc;
                }
                A172102_terms[A172102_cnt++] = A172102_sum;
            }
        }
    }
    return A172102_terms[(size_t)n - 1];
}
