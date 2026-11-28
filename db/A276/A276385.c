/*
 * A276385  Defined by the properties that it starts with 2, and when you
 *          successively apply DIFF, RUNS, BISECT, RUNS you get (4,1,3,1)
 *          repeated infinitely often.
 * https://oeis.org/A276385
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   undo the operations: RUNS^-1 of (4,1,3,1)^inf is B = (5,5,5,5,
 *            6,5,5,5,6)^inf, BISECT^-1 gives B1,1,B2,1,..., RUNS^-1 gives the
 *            differences 3^B1 2 3^B2 2 ..., and a(1) = 2; the differences
 *            repeat every 56 terms, adding 159, so a(n+56) = a(n) + 159
 * Range:     u8 n <= 90, u16 n <= 23081, u32 n <= 40000, u64 n <= 40000,
 *            u128 n <= 40000, big any n
 * Validated: full, pass, 40000 terms through n = 40000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* The old code used n + floor(n t), t the tribonacci constant (A140099); the
   entry notes that the two agree only through n = 17160 (159/56 is close to
   1 + t but not equal). */
seq_t a(idx_t n)
{
    static const unsigned char B[9] = {5, 5, 5, 5, 6, 5, 5, 5, 6};
    static uint16_t first[57];
    static int ready = 0;
    uint64_t q, r;
    if (!ready) {
        int i, j, k = 0;
        first[0] = 2;
        for (i = 0; i < 9; i++) {
            for (j = 0; j < B[i]; j++, k++) first[k + 1] = (uint16_t)(first[k] + 3);
            first[k + 1] = (uint16_t)(first[k] + 2); k++;
        }
        ready = 1;
    }
    if (n < 1) return (seq_t)0;
    q = ((uint64_t)n - 1) / 56;
    r = ((uint64_t)n - 1) % 56;
    return (seq_t)159 * (seq_t)q + (seq_t)first[r];
}
