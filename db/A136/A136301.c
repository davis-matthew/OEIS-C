/*
 * A136301  Frequency of occurrence for each possible "probability of
 *          derangement" for a Secret Santa drawing in which each person draws
 *          a name in sequence and the only person who does not draw someone
 *          else's name is the one who draws the final name.
 * https://oeis.org/A136301
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  uned, nonn, tabf
 * Formula:   a(n) counts derangements pi of {1..c+1} (n in column c, offset
 *            n-(2^(c-1)+2) read as bits b_2..b_c, b_2 most significant) with
 *            pi(j)<j exactly when b_j=1 (pi(1)>1, pi(c+1)<c+1); computed by a
 *            DP over open arcs
 * Range:     u8 n <= 36, u16 n <= 257, u32 n <= 257, u64 n <= 257,
 *            u128 n <= 257, big any n
 * Validated: full, pass, 255 terms through n = 257 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    int c = 1;
    while (c < 63 && (((idx_t)1 << c) + 2) <= n) c++;
    idx_t off = n - (((idx_t)1 << (c - 1)) + 2);
    int N = c + 1;
    seq_t *cur = mem_new(seq_t, N + 3);
    seq_t *nxt = mem_new(seq_t, N + 3);
    cur[0] = 1;
    for (int i = 1; i <= N; i++) {
        bool isE;
        if (i == 1) isE = true;
        else if (i == N) isE = false;
        else isE = (((off >> (c - i)) & 1) == 0);
        for (int m = 0; m <= N + 2; m++) nxt[m] = 0;
        for (int m = 0; m < i && m <= N; m++) {
            seq_t v = cur[m];
            if (v == 0) continue;
            seq_t mm = (seq_t)m;
            if (isE) {
                nxt[m] += v * mm;
                nxt[m + 1] += v;
            } else if (m >= 1) {
                nxt[m - 1] += v * mm * mm;
                nxt[m] += v * mm;
            }
        }
        seq_t *t = cur; cur = nxt; nxt = t;
    }
    seq_t res = cur[0];
    mem_free(cur);
    mem_free(nxt);
    return res;
}
