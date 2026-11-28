/*
 * A110630  Every 2nd term of A083954 such that the self-convolution 2nd power
 *          is congruent modulo 8 to A083954, which consists entirely of
 *          numbers 1 through 4.
 * https://oeis.org/A110630
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A083954(2n); with A(x)=Sum a(n)x^n, G(x)=A(x)^2 mod 8 has
 *            G(2n)=a(n) and G(odd)=4, all terms in 1..4. Computed by
 *            convolution recurrence mod 4
 * Range:     u8 n <= 104, u16 n <= 104, u32 n <= 104, u64 n <= 104,
 *            u128 n <= 104, big any n
 * Validated: partial, pass, 105 terms through n = 104 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static unsigned char *tab_a = 0;
static size_t tab_cnt = 0;

static void extend_tab(size_t need)
{
    size_t N = need;
    if (N < 1024) N = 1024;
    if (N < tab_cnt * 2) N = tab_cnt * 2;
    unsigned char *t = (unsigned char *)malloc(N);
    size_t k;
    t[0] = 1; /* unused slot 0 holds a(0)=1 */
    for (k = 1; k < N; k++) {
        long s = 0;
        long r;
        if (k & 1) {
            size_t m = (k - 1) / 2, i;
            for (i = 1; i <= m; i++) s += (long)t[i] * (long)t[k - i];
            r = ((2 - s) % 4 + 4) % 4;
        } else {
            size_t h = k / 2, i;
            long ah = t[h];
            for (i = 1; i + 1 <= h; i++) s += (long)t[i] * (long)t[k - i];
            r = (((ah - ah * ah) / 2 - s) % 4 + 4) % 4;
        }
        t[k] = (unsigned char)(r == 0 ? 4 : r);
    }
    if (tab_a) free(tab_a);
    tab_a = t;
    tab_cnt = N;
}

seq_t a(idx_t n)
{
    if ((size_t)n >= tab_cnt) extend_tab((size_t)n + 1);
    return (seq_t)tab_a[(size_t)n];
}
