/*
 * A353310  Number of terms encountered when iterating A353313, before
 *          reaching the first term that is a part of a finite cycle, or -1 if
 *          no finite cycle is ever reached.
 * https://oeis.org/A353310
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A353311(n) - A353312(n) = tail length mu of the orbit of
 *            n under f, f(3k)=k, f(3k+r)=5k+3+r (r=1,2); found by Brent cycle
 *            detection, -1 if no cycle found within a step cap
 * Range:     u8 n <= 1, u16 n <= 1, u32 n <= 98, u64 n <= 98, u128 n <= 98,
 *            big any n
 * Validated: partial, pass, 99 terms through n = 98 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A353310_step(seq_t x)
{
    seq_t k = x / 3;
    seq_t r = x % 3;
    if (r == 0)
        return k;
    return 5 * k + 3 + r;
}

seq_t a(idx_t n)
{
    const uint64_t MAX_STEPS = 5000000ULL;
    seq_t x0 = (seq_t)n;
    uint64_t power = 1, lam = 1, steps = 0;
    seq_t tortoise = x0;
    seq_t hare = A353310_step(x0);

    while (tortoise != hare) {
        if (++steps > MAX_STEPS)
            return (seq_t)-1;
        if (power == lam) {
            tortoise = hare;
            power *= 2;
            lam = 0;
        }
        hare = A353310_step(hare);
        lam++;
    }

    tortoise = x0;
    hare = x0;
    for (uint64_t i = 0; i < lam; i++)
        hare = A353310_step(hare);

    uint64_t mu = 0;
    while (tortoise != hare) {
        tortoise = A353310_step(tortoise);
        hare = A353310_step(hare);
        mu++;
    }

    return (seq_t)mu;
}
