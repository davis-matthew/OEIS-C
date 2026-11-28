/*
 * A212444  Iterates A212439, starting from 0.
 * https://oeis.org/A212444
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n+1) = 2*a(n) + (A181935(a(n)) mod 2), a(0) = 0; the binary
 *            string of a(n) is built by appending parity bits
 * Range:     u8 n <= 8, u16 n <= 16, u32 n <= 32, u64 n <= 64, u128 n <= 128,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>

static int A212444_curling(const unsigned char *s, int L)
{
    int best = 1;
    for (int l = 1; l <= L / 2; ++l) {
        if (L / l <= best) break;
        int r = 0;
        while (L - 1 - r - l >= 0 && s[L - 1 - r] == s[L - 1 - r - l]) ++r;
        int reps = r / l + 1;
        if (reps > best) best = reps;
    }
    return best;
}

seq_t a(idx_t n)
{
    int N = (int)n;
    unsigned char *s = (unsigned char *)malloc((size_t)N + 2);
    int L = 1;
    s[0] = 0;
    for (int step = 0; step < N; ++step) {
        unsigned char p = (unsigned char)(A212444_curling(s, L) & 1);
        if (L == 1 && s[0] == 0) {
            s[0] = p;
        } else {
            s[L++] = p;
        }
    }
    seq_t v = 0;
    for (int i = 0; i < L; ++i) {
        v = (v << 1) | (seq_t)s[i];
    }
    free(s);
    return v;
}
