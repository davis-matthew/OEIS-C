/*
 * A324477  k appears t+1 times, where t = A364377(k) is the number of
 *          trailing zeros in the greedy Jacobsthal representation of k,
 *          A265747(k).
 * https://oeis.org/A324477
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = k where k is the n-th term of the sequence in which each
 *            k >= 1 is repeated A364377(k)+1 times; A364377(k) = number of
 *            trailing 0's in the greedy Jacobsthal representation of k
 *            (computed directly)
 * Range:     u8 n <= 481, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A324477_J[64];
static int A324477_init = 0;

static void A324477_setup(void)
{
    if (A324477_init) return;
    A324477_J[0] = 1;
    A324477_J[1] = 1;
    for (int i = 2; i < 64; i++)
        A324477_J[i] = A324477_J[i-1] + 2 * A324477_J[i-2];
    A324477_init = 1;
}

static uint64_t A324477_t(uint64_t k)
{
    uint64_t rem = k;
    int min_idx = 64;
    int top = 63;
    while (rem > 0) {
        while (top > 1 && A324477_J[top] > rem) top--;
        if (top < min_idx) min_idx = top;
        rem -= A324477_J[top];
    }
    return (min_idx <= 1) ? 0 : (uint64_t)(min_idx - 1);
}

seq_t a(idx_t n)
{
    A324477_setup();
    uint64_t count = 0;
    uint64_t k = 0;
    uint64_t target = (uint64_t)n;
    while (count < target) {
        k++;
        count += A324477_t(k) + 1;
    }
    return (seq_t)k;
}
