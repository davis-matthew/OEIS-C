/*
 * A379401  Rectangular array, read by descending antidiagonals: the Type 1
 *          runlength index array of A039701 (primes mod 3); see Comments.
 * https://oeis.org/A379401
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   Type 1 runlength index array of A039701 (p(n) mod 3), read by
 *            descending antidiagonals. Row k lists the indices of the run
 *            starts in the subsequence left after removing rows 1..k-1.
 *            Computed by sieve and iterated run-start extraction
 * Range:     u8 n <= 26, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 60 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

/* Fill res[0..N-1] with prime(i+1) % 3. */
static void A379401_residues(size_t N, unsigned char *res)
{
    size_t L = N * 2 + 100;
    for (;;) {
        unsigned char *comp = (unsigned char *)calloc(L + 1, 1);
        size_t cnt = 0, i, j;
        if (!comp) return;
        for (i = 2; i <= L && cnt < N; i++) {
            if (!comp[i]) {
                res[cnt++] = (unsigned char)(i % 3);
                if ((uint64_t)i * i <= (uint64_t)L)
                    for (j = i * i; j <= L; j += i) comp[j] = 1;
            }
        }
        free(comp);
        if (cnt >= N) return;
        L *= 2;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    idx_t d = 1;
    while (d * (d + 1) / 2 < n) d++;
    idx_t i = n - d * (d - 1) / 2 - 1;
    idx_t row = i + 1;
    idx_t col = d - i;

    size_t N = 4096;
    for (;;) {
        unsigned char *res = (unsigned char *)malloc(N);
        size_t *cur = (size_t *)malloc(N * sizeof(size_t));
        size_t *nxt = (size_t *)malloc(N * sizeof(size_t));
        if (!res || !cur || !nxt) {
            free(res); free(cur); free(nxt);
            return 0;
        }
        A379401_residues(N, res);
        size_t m = N, j;
        for (j = 0; j < N; j++) cur[j] = j;
        bool found = false;
        size_t answer = 0;
        for (idx_t k = 1; k <= row && !found; k++) {
            int prev = -1;
            size_t cnt = 0, mm = 0;
            for (j = 0; j < m; j++) {
                int v = res[cur[j]];
                if (v != prev) {
                    cnt++;
                    if (k == row && (idx_t)cnt == col) {
                        answer = cur[j] + 1;
                        found = true;
                        break;
                    }
                } else {
                    nxt[mm++] = cur[j];
                }
                prev = v;
            }
            size_t *t = cur; cur = nxt; nxt = t;
            m = mm;
        }
        free(res); free(cur); free(nxt);
        if (found) return (seq_t)answer;
        N *= 2;
        if (N > ((size_t)1 << 27)) return 0;
    }
}
