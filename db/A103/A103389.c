/*
 * A103389  Primes in A103379.
 * https://oeis.org/A103389
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = n-th distinct prime value of A103379, where A103379(k) =
 *            A103379(k-11) + A103379(k-12), A103379(1..12) = 1. Computed by
 *            running the recurrence (nondecreasing) and testing each new
 *            distinct value for primality
 * Range:     u8 n <= 10, u16 n <= 16, u32 n <= 26, u64 n <= 35, u128 n <= 35,
 *            big any n
 * Validated: partial, pass, 35 terms through n = 35 (2026-11-21)
 * Helpers:   is_prime_seq, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"
#include "../utils/is_prime_seq.h"

static seq_t *A103389_primes = NULL;
static size_t A103389_cnt = 0;
static size_t A103389_cap = 0;
static seq_t A103389_win[12];
static idx_t A103389_pos = 0;
static seq_t A103389_last = 0;
static bool A103389_init = false;

static void A103389_step(void)
{
    seq_t t;
    idx_t i;
    if (!A103389_init) {
        int k;
        for (k = 0; k < 12; k++) A103389_win[k] = (seq_t)1;
        A103389_init = true;
        A103389_last = (seq_t)0;
        A103389_pos = 0;
    }
    i = ++A103389_pos;
    if (i <= 12) {
        t = (seq_t)1;
    } else {
        A103389_win[i % 12] = A103389_win[i % 12] + A103389_win[(i + 1) % 12];
        t = A103389_win[i % 12];
    }
    if (t != A103389_last) {
        A103389_last = t;
        if (is_prime_seq(t)) {
            if (A103389_cnt + 1 > A103389_cap) {
                size_t nc = A103389_cap ? A103389_cap * 2 : 64;
                seq_t *np = mem_resize(seq_t, A103389_primes, nc);
                if (!np) abort();
                A103389_primes = np;
                A103389_cap = nc;
            }
            A103389_primes[A103389_cnt++] = t;
        }
    }
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    while (A103389_cnt < (size_t)n) A103389_step();
    return A103389_primes[n - 1];
}
