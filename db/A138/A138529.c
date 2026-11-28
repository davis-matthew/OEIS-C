/*
 * A138529  a(n) = Sum_{k=1..n} A138528(k).
 * https://oeis.org/A138529
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = Sum_{k=1..n} A138528(k), where A138528 is 1 followed by
 *            runs (1,2,...,S_r), S_r = a(r); computed by generating terms and
 *            prefix sums
 * Range:     u8 n <= 56, u16 n <= 1717, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    static seq_t *pref = NULL;   /* pref[i] = sum_{k=1..i} A138528(k) */
    static idx_t cap = 0;
    static idx_t used = 0;
    static idx_t runNumber = 0;
    static idx_t runLen = 0;
    static idx_t runPos = 0;

    if (used == 0) {
        cap = 64;
        pref = mem_new(seq_t, cap);
        if (!pref) exit(EXIT_FAILURE);
        pref[1] = (seq_t)1;
        used = 1;
        runNumber = 1;
        runLen = 1;
        runPos = 0;
    }

    if (n + 2 >= cap) {
        idx_t new_cap = cap;
        while (new_cap <= n + 2) new_cap <<= 1;
        seq_t *tmp = mem_resize(seq_t, pref, new_cap);
        if (!tmp) exit(EXIT_FAILURE);
        pref = tmp;
        cap = new_cap;
    }

    for (idx_t i = used + 1; i <= n; ++i) {
        pref[i] = pref[i - 1] + (seq_t)(runPos + 1);
        runPos++;
        if (runPos == runLen) {
            runNumber++;
            runLen = (idx_t)(unsigned long long)pref[runNumber];
            runPos = 0;
        }
    }
    if (n > used) used = n;
    return pref[n];
}
