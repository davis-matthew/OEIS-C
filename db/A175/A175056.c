/*
 * A175056  Inverse permutation to A175055.
 * https://oeis.org/A175056
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = k such that A175055(k) = n, i.e. the rank of m in
 *            A033015, where m is n written in binary with every run of equal
 *            bits lengthened by one digit. The rank is found by counting the
 *            numbers below m whose binary runs all have length >= 2, then
 *            adding 1
 * Range:     u8 n <= 71, u16 n <= 71, u32 n <= 71, u64 n <= 71, u128 n <= 71,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 71 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    int nb[70];
    int nl = 0;
    {
        int top = 63;
        while (!((n >> top) & 1)) top--;
        for (int i = top; i >= 0; --i) nb[nl++] = (int)((n >> i) & 1);
    }
    /* m: each run of n lengthened by one */
    int b[160];
    int L = 0;
    for (int i = 0; i < nl; ) {
        int j = i;
        while (j < nl && nb[j] == nb[i]) j++;
        int r = j - i + 1;
        for (int k = 0; k < r; ++k) b[L++] = nb[i];
        i = j;
    }
    /* G1[r]: ways to append r bits when the current run has length 1;
       G2[r]: same when the current run has length >= 2. */
    seq_t *G1 = mem_new(seq_t, L + 2);
    seq_t *G2 = mem_new(seq_t, L + 2);
    G1[0] = 0;
    G2[0] = 1;
    for (int r = 1; r <= L; ++r) {
        G1[r] = G2[r - 1];
        G2[r] = G2[r - 1] + G1[r - 1];
    }
    seq_t total = 0;
    /* valid numbers with fewer bits: lengths 2..L-1 */
    for (int l = 2; l < L; ++l) total += G1[l - 1];
    /* valid numbers with L bits, less than m */
    int run = 1; /* length of the run ending at position i-1 (capped at 2) */
    for (int i = 1; i < L; ++i) {
        if (b[i] == 1) {
            int rem = L - i - 1;
            if (b[i - 1] == 0) {
                /* putting 0 here extends the 0-run, so that run has length >= 2 */
                total += G2[rem];
            } else if (run >= 2) {
                /* end the 1-run (length >= 2) and start a new 0-run of length 1 */
                total += G1[rem];
            }
        }
        if (b[i] == b[i - 1]) run = 2; else run = 1;
    }
    total += 1;
    mem_free(G1);
    mem_free(G2);
    return total;
}
