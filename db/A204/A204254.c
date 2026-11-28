/*
 * A204254  Permanent of the n-th principal submatrix of A204253.
 * https://oeis.org/A204254
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = permanent of the n X n matrix M(i,j) = 1+((i+j) mod 3),
 *            i,j=1..n (A204253 principal submatrix). Computed by grouping
 *            indices by residue mod 3 and summing over 3x3 contingency tables
 *            k with row sums r_a and column sums r_b: sum
 *            prod(r_a!)*prod(r_b!)/prod(k_ab!) * prod w_ab^k_ab
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 10, u64 n <= 16, u128 n <= 18,
 *            big any n
 * Validated: partial, pass, 18 terms through n = 18 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    int N = (int)n;
    int r[3];
    r[0] = N / 3;
    r[1] = (N + 2) / 3;
    r[2] = (N + 1) / 3;
    int W = N + 1;

    seq_t *B = mem_new(seq_t, (long long)W * W);
    seq_t *F = mem_new(seq_t, W);
    seq_t *P2 = mem_new(seq_t, W);
    seq_t *P3 = mem_new(seq_t, W * 3 + 1);
    for (int i = 0; i < W; i++) {
        B[(long long)i * W + 0] = 1;
        for (int j = 1; j <= i; j++) {
            seq_t v = B[(long long)(i - 1) * W + (j - 1)];
            if (j <= i - 1) v = v + B[(long long)(i - 1) * W + j];
            B[(long long)i * W + j] = v;
        }
    }
    F[0] = 1;
    P2[0] = 1;
    P3[0] = 1;
    for (int i = 1; i < W; i++) {
        F[i] = F[i - 1] * (seq_t)i;
        P2[i] = P2[i - 1] * 2;
        P3[i] = P3[i - 1] * 3;
    }

    seq_t total = 0;
    for (int k00 = 0; k00 <= r[0]; k00++) {
        for (int k01 = 0; k00 + k01 <= r[0]; k01++) {
            int k02 = r[0] - k00 - k01;
            for (int k10 = 0; k10 <= r[1] && k00 + k10 <= r[0]; k10++) {
                for (int k11 = 0; k10 + k11 <= r[1]; k11++) {
                    int k12 = r[1] - k10 - k11;
                    int k20 = r[0] - k00 - k10;
                    int k21 = r[1] - k01 - k11;
                    int k22 = r[2] - k20 - k21;
                    if (k20 < 0 || k21 < 0 || k22 < 0) continue;
                    int k[3][3];
                    k[0][0] = k00; k[0][1] = k01; k[0][2] = k02;
                    k[1][0] = k10; k[1][1] = k11; k[1][2] = k12;
                    k[2][0] = k20; k[2][1] = k21; k[2][2] = k22;
                    seq_t t = 1;
                    int e2 = 0, e3 = 0;
                    for (int x = 0; x < 3; x++) {
                        /* row multinomial */
                        t = t * B[(long long)r[x] * W + k[x][0]];
                        t = t * B[(long long)(r[x] - k[x][0]) * W + k[x][1]];
                        /* column multinomial */
                        t = t * B[(long long)r[x] * W + k[0][x]];
                        t = t * B[(long long)(r[x] - k[0][x]) * W + k[1][x]];
                        for (int y = 0; y < 3; y++) {
                            t = t * F[k[x][y]];
                            int w = 1 + ((x + y) % 3);
                            if (w == 2) e2 += k[x][y];
                            else if (w == 3) e3 += k[x][y];
                        }
                    }
                    t = t * P2[e2] * P3[e3];
                    total = total + t;
                }
            }
        }
    }
    mem_free(B);
    mem_free(F);
    mem_free(P2);
    mem_free(P3);
    return total;
}
