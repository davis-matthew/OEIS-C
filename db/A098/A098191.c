/*
 * A098191  The values within a cycle of length 53 of the map x->A098189(x),
 *          sorted.
 * https://oeis.org/A098191
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, fini
 * Formula:   a(n) = n-th smallest element of the 53-cycle of x -> A034448(x)
 *            - phi(x) containing 1500 (found by iterating the map from 1500
 *            and sorting the cycle)
 * Range:     u8 none, u16 n <= 53, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: full, pass, 53 terms through n = 53 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

static uint64_t A098191_f(uint64_t m)
{
    uint64_t r = m, su = 1, phi = 1, p;
    for (p = 2; p * p <= r; p++) {
        if (r % p == 0) {
            uint64_t pe = 1, ph = 1;
            while (r % p == 0) {
                r /= p;
                ph = (pe == 1) ? (p - 1) : ph * p;
                pe *= p;
            }
            su *= (1 + pe);
            phi *= ph;
        }
    }
    if (r > 1) {
        su *= (1 + r);
        phi *= (r - 1);
    }
    return su - phi;
}

static uint64_t A098191_tab[53];
static bool A098191_ready = false;

static void A098191_build(void)
{
    uint64_t x = 1500, y;
    int i, j, len = 0;
    for (i = 0; i < 200; i++) x = A098191_f(x);
    y = x;
    do {
        if (len < 53) A098191_tab[len] = y;
        len++;
        y = A098191_f(y);
    } while (y != x && len < 1000);
    /* insertion sort */
    for (i = 1; i < 53; i++) {
        uint64_t v = A098191_tab[i];
        j = i - 1;
        while (j >= 0 && A098191_tab[j] > v) {
            A098191_tab[j + 1] = A098191_tab[j];
            j--;
        }
        A098191_tab[j + 1] = v;
    }
    A098191_ready = true;
}

seq_t a(idx_t n)
{
    if (n < 1 || n > 53) return 0;
    if (!A098191_ready) A098191_build();
    return (seq_t)A098191_tab[n - 1];
}
