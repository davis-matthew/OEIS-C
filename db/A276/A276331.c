/*
 * A276331  a(0) = 0 and for n >= 1, a(n) = n minus the largest term of
 *          A001563 that divides n.
 * https://oeis.org/A276331
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 0; a(n) = n - A276330(n), where A276330(n) is the largest
 *            k*k! (k >= 1) dividing n (trial over terms of A001563)
 * Range:     u8 n <= 256, u16 n <= 4320, u32 n <= 4320, u64 n <= 4320,
 *            u128 n <= 4320, big any n
 * Validated: full, pass, 4321 terms through n = 4320 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    unsigned __int128 N = (unsigned __int128)n;
    unsigned __int128 fact = 1;
    unsigned __int128 best = 1;
    for (unsigned k = 1; ; k++) {
        fact *= k;
        unsigned __int128 term = fact * k;
        if (term > N) break;
        if (N % term == 0) best = term;
    }
    return (seq_t)(N - best);
}
