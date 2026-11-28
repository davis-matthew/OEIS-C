/*
 * A103388  Primes in A103378.
 * https://oeis.org/A103388
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = n-th distinct prime in A103378, where A103378(k) =
 *            A103378(k-10) + A103378(k-11) for k > 11 and A103378(k) = 1 for
 *            1 <= k <= 11 (found by running the recurrence and testing each
 *            new term for primality)
 * Range:     u8 n <= 10, u16 n <= 17, u32 n <= 27, u64 n <= 34, u128 n <= 34,
 *            big any n
 * Validated: partial, pass, 34 terms through n = 34 (2026-11-21)
 * Helpers:   is_prime_seq, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"
#include "../utils/is_prime_seq.h"

static seq_t A103388_win[11];
static bool A103388_init = false;
static seq_t *A103388_pr = NULL;
static idx_t A103388_cnt = 0;
static idx_t A103388_cap = 0;
static idx_t A103388_steps = 0;

static void A103388_push(seq_t v)
{
    if (A103388_cnt >= A103388_cap) {
        idx_t nc = A103388_cap ? A103388_cap * 2 : 64;
        if (A103388_pr == NULL)
            A103388_pr = mem_new(seq_t, nc);
        else
            A103388_pr = mem_resize(seq_t, A103388_pr, nc);
        A103388_cap = nc;
    }
    A103388_pr[A103388_cnt++] = v;
}

seq_t a(idx_t n)
{
    if (n < 1)
        return (seq_t)0;
    if (!A103388_init) {
        for (int i = 0; i < 11; i++)
            A103388_win[i] = (seq_t)1;
        A103388_init = true;
    }
    while (A103388_cnt < n) {
        if (A103388_steps > 400000)
            return (seq_t)0;
        A103388_steps++;
        seq_t v = A103388_win[0] + A103388_win[1];
        for (int i = 0; i < 10; i++)
            A103388_win[i] = A103388_win[i + 1];
        A103388_win[10] = v;
        if (A103388_cnt > 0 && !(v > A103388_pr[A103388_cnt - 1]))
            continue;
        if (v > (seq_t)2 && (v % 2) == 0)
            continue;
        if (is_prime_seq(v))
            A103388_push(v);
    }
    return A103388_pr[n - 1];
}
