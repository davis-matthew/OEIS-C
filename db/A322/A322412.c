/*
 * A322412  Compound tribonacci sequence with a(n) = A278041(A278040(n)), for
 *          n >= 0.
 * https://oeis.org/A322412
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = 4*A278040(n) + 3*A278039(n) + 2*(n+3), where with weights
 *            w_0=1, w_1=2, w_2=4, w_k=w_{k-1}+w_{k-2}+w_{k-3} and the greedy
 *            representation n = Sum d_j*w_j: A278039(n) = Sum d_j*w_{j+1},
 *            A278040(n) = 1 + Sum d_j*w_{j+2}
 * Range:     u8 n <= 11, u16 n <= 58, u32 n <= 58, u64 n <= 58, u128 n <= 58,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 58 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t w[100];
    w[0] = 1; w[1] = 2; w[2] = 4;
    for (int i = 3; i < 100; i++) w[i] = w[i-1] + w[i-2] + w[i-3];

    seq_t rem = (seq_t)n;
    int top = 0;
    while (top < 96 && w[top + 1] <= rem) top++;

    seq_t sA = 0, sB = 0;
    for (int j = top; j >= 0; j--) {
        if (rem >= w[j]) {
            rem -= w[j];
            sA += w[j + 2];
            sB += w[j + 1];
        }
    }
    seq_t A = 1 + sA;
    return 4 * A + 3 * sB + 2 * ((seq_t)n + 3);
}
