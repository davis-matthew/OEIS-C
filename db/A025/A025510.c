/*
 * A025510  Least k>1 such that complement of first n terms of A006928 repeats
 *          beginning at k-th term.
 * https://oeis.org/A025510
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k>1 such that A006928(k..k+n-1) equals the
 *            complement (1<->2) of A006928(1..n); found by generating A006928
 *            and searching with KMP, doubling the length until a match
 *            appears
 * Range:     u8 n <= 27, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 60 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

seq_t a(idx_t n) {
    size_t N = (size_t)n;
    size_t L = 4 * N + 64;
    for (;;) {
        size_t need = L + 2, len, j, i;
        unsigned char *s = (unsigned char *)malloc(need + 8);
        unsigned char *pat = (unsigned char *)malloc(N + 2);
        int *fail = (int *)malloc((N + 2) * sizeof(int));
        size_t m = 0;
        size_t found = 0;
        s[1] = 1; s[2] = 2; s[3] = 2;
        len = 3; j = 3;
        while (len < need) {
            unsigned char v = (unsigned char)(3 - s[len]);
            unsigned char r = s[j];
            unsigned char t;
            for (t = 0; t < r && len < need + 4; t++) s[++len] = v;
            j++;
        }
        /* A(1)=1, A(i)=s[i+1] for i>=2 ; pattern is complement of A(1..n) */
        pat[0] = (unsigned char)(3 - 1);
        for (i = 2; i <= N; i++) pat[i - 1] = (unsigned char)(3 - s[i + 1]);
        fail[0] = 0;
        {
            size_t q = 0;
            for (i = 1; i < N; i++) {
                while (q > 0 && pat[i] != pat[q]) q = (size_t)fail[q - 1];
                if (pat[i] == pat[q]) q++;
                fail[i] = (int)q;
            }
        }
        for (i = 2; i <= L; i++) {
            unsigned char c = s[i + 1];
            while (m > 0 && (m == N || pat[m] != c)) m = (size_t)fail[m - 1];
            if (pat[m] == c) m++;
            if (m == N) { found = i - N + 1; break; }
        }
        free(s); free(pat); free(fail);
        if (found) return (seq_t)found;
        L *= 2;
    }
}
