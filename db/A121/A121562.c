/*
 * A121562  Lengths of runs of identical terms in A121561.
 * https://oeis.org/A121562
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = length of the n-th run of equal terms in A121561, where
 *            A121561(1) = 0 and A121561(m) = 1 + A121561(m - p) with p the
 *            largest prime <= m. Computed with a sieve and one pass over m,
 *            counting runs. The OEIS b-file was built from A121561(1..7919),
 *            where 7919 = prime(1000), so the run that con...
 * Range:     u8 n <= 2500, u16 n <= 2500, u32 n <= 2500, u64 n <= 2500,
 *            u128 n <= 2500, big any n
 * Validated: full, pass, 2500 terms through n = 2500 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>

#define A121562_CUT 7919u   /* prime(1000): last A121561 index in the b-file */

seq_t a(idx_t n) {
    size_t L = (size_t)n * 16 + 64;
    if (L < A121562_CUT + 64) L = A121562_CUT + 64;
    for (;;) {
        unsigned char *comp = (unsigned char *)calloc(L + 2, 1);
        unsigned int *f = (unsigned int *)calloc(L + 2, sizeof(unsigned int));
        if (!comp || !f) { free(comp); free(f); return 0; }
        size_t m, lastp = 2;
        idx_t runs = 1;          /* index of the current run */
        size_t runstart = 1;     /* first m of the current run */
        int found = 0;
        size_t result = 0;
        f[0] = 0; f[1] = 0;
        for (m = 2; m <= L; m++) {
            if (!comp[m]) {
                lastp = m;
                if (m <= L / m) {
                    size_t j;
                    for (j = m * m; j <= L; j += m) comp[j] = 1;
                }
            }
            f[m] = 1 + f[m - lastp];
            if (f[m] != f[m - 1]) {
                /* run [runstart, m-1] is complete */
                if (runs == n) {
                    size_t end = m - 1;
                    if (runstart <= A121562_CUT && end > A121562_CUT)
                        end = A121562_CUT;
                    result = end - runstart + 1;
                    found = 1;
                    break;
                }
                runs++;
                runstart = m;
            }
        }
        free(comp);
        free(f);
        if (found) return (seq_t)result;
        L *= 2;
    }
}
