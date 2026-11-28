/*
 * A269753  Number of active (ON, black) cells in n-th stage of growth of
 *          two-dimensional cellular automaton defined by "Rule 30", based on
 *          the 5-celled von Neumann neighborhood.
 * https://oeis.org/A269753
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = number of ON cells after n steps of the outer-totalistic
 *            5-neighbor (von Neumann) CA, Rule 30: new = bit (2*(sum of 4
 *            neighbors)+center) of 30; start with one ON cell. Computed by
 *            direct simulation
 * Range:     u8 n <= 13, u16 n <= 262, u32 n <= 300, u64 n <= 300,
 *            u128 n <= 300, big any n
 * Validated: full, pass, 301 terms through n = 300 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>

seq_t a(idx_t n)
{
    int N = (int)n;
    int W = 2 * N + 3;
    int off = N + 1;
    unsigned char *cur = (unsigned char *)calloc((size_t)W * W, 1);
    unsigned char *nxt = (unsigned char *)calloc((size_t)W * W, 1);
    cur[(size_t)off * W + off] = 1;
    for (int s = 1; s <= N; s++) {
        int lo = off - s, hi = off + s;
        if (lo < 1) lo = 1;
        if (hi > W - 2) hi = W - 2;
        for (int y = lo; y <= hi; y++) {
            for (int x = lo; x <= hi; x++) {
                size_t i = (size_t)y * W + x;
                int sum = cur[i - 1] + cur[i + 1] + cur[i - W] + cur[i + W];
                int idx = 2 * sum + cur[i];
                nxt[i] = (unsigned char)((30 >> idx) & 1);
            }
        }
        unsigned char *t = cur; cur = nxt; nxt = t;
    }
    unsigned long long cnt = 0;
    for (size_t i = 0; i < (size_t)W * W; i++) cnt += cur[i];
    free(cur);
    free(nxt);
    return (seq_t)cnt;
}
