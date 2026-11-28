/*
 * A181664  Let f(m) = number of steps needed to reach a Harshad number when
 *          the map k->A062028(l) is iterated starting at m; a(n) = smallest m
 *          such that f(m) = n.
 * https://oeis.org/A181664
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = smallest m such that f(m) = n, where f(m) is the number
 *            of iterations of k -> k + digitsum(k) needed to go from m to a
 *            Harshad number; found by a forward search over m
 * Range:     u8 n <= 9, u16 n <= 100, u32 n <= 100, u64 n <= 100,
 *            u128 n <= 100, big any n
 * Validated: partial, pass, 100 terms through n = 100 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A181664_digsum(seq_t x)
{
    seq_t s = 0;
    while (x != 0) {
        s += x % 10;
        x /= 10;
    }
    return s;
}

static int A181664_steps(seq_t m)
{
    int c = 0;
    seq_t x = m;
    for (;;) {
        seq_t s = A181664_digsum(x);
        if (x % s == 0) return c;
        x += s;
        c++;
    }
}

seq_t a(idx_t n)
{
    static seq_t found[256];
    static bool have[256];
    static seq_t cur = 1;
    if (n >= 256) return 0;
    while (!have[n]) {
        int f = A181664_steps(cur);
        if (f < 256 && !have[f]) {
            have[f] = true;
            found[f] = cur;
        }
        cur++;
    }
    return found[n];
}
