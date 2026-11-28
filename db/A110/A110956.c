/*
 * A110956  a(n) = permanent of the n X n matrix M of zeros and ones defined
 *          as follows: if we concatenate the rows of M to form a vector v of
 *          length n^2, v_i = 0 if i is an entry from the sequence A045506
 *          (inscribe 2 spheres of curvature 2 inside sphere of curvature -1,
 *          continue to inscribe spheres where po...
 * https://oeis.org/A110956
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = permanent of the n X n 0/1 matrix M with M[r][c] = 0 *
 *            (0-based r, c) iff (n*r + c) == 0 (mod 3) and (r,c) != (0,0),
 *            i.e. the * zero positions of v are exactly the positive
 *            multiples of 3 (this * reproduces the listed terms 2, 6, 20, 0,
 *            368, 2016). * Rows split into 3 types t = n*r mod 3 a...
 * Range:     u8 n <= 6, u16 n <= 8, u32 n <= 8, u64 n <= 8, u128 n <= 8,
 *            big any n
 * Validated: partial, pass, 6 terms through n = 8 (2026-11-21)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include "../utils/binomial.h"

static seq_t A110956_fact(idx_t m)
{
    seq_t f = (seq_t)1;
    idx_t i;
    for (i = 2; i <= m; i++)
        f *= (seq_t)i;
    return f;
}

/* Count perfect matchings of the block-structured bipartite graph:
 * R[t] rows of type t, C[k] columns of class k, type t forbidden in
 * class (3 - t) % 3. */
static seq_t A110956_blockperm(const idx_t R[3], const idx_t C[3])
{
    idx_t k1[3], k2[3];
    int t;
    seq_t total = (seq_t)0;
    seq_t fC;
    idx_t y0, y1, y2;

    if (R[0] + R[1] + R[2] != C[0] + C[1] + C[2])
        return (seq_t)0;

    for (t = 0; t < 3; t++) {
        int forb = (3 - t) % 3;
        int k, j = 0;
        for (k = 0; k < 3; k++) {
            if (k == forb)
                continue;
            if (j == 0)
                k1[t] = (idx_t)k;
            else
                k2[t] = (idx_t)k;
            j++;
        }
    }

    fC = A110956_fact(C[0]) * A110956_fact(C[1]) * A110956_fact(C[2]);

    for (y0 = 0; y0 <= R[0]; y0++) {
        for (y1 = 0; y1 <= R[1]; y1++) {
            for (y2 = 0; y2 <= R[2]; y2++) {
                idx_t cnt[3] = {0, 0, 0};
                cnt[k1[0]] += y0; cnt[k2[0]] += R[0] - y0;
                cnt[k1[1]] += y1; cnt[k2[1]] += R[1] - y1;
                cnt[k1[2]] += y2; cnt[k2[2]] += R[2] - y2;
                if (cnt[0] != C[0] || cnt[1] != C[1] || cnt[2] != C[2])
                    continue;
                {
                    seq_t term = binomial(R[0], y0);
                    term *= binomial(R[1], y1);
                    term *= binomial(R[2], y2);
                    term *= fC;
                    total += term;
                }
            }
        }
    }
    return total;
}

seq_t a(idx_t n)
{
    idx_t R[3] = {0, 0, 0};
    idx_t C[3] = {0, 0, 0};
    idx_t i;
    unsigned nm = (unsigned)(n % 3);
    seq_t res;

    if (n == 0)
        return (seq_t)1;

    for (i = 0; i < n; i++) {
        unsigned t = (nm * (unsigned)(i % 3)) % 3;
        R[t]++;
        C[i % 3]++;
    }

    /* matchings not using the exceptional cell (0,0) */
    res = A110956_blockperm(R, C);

    /* matchings using cell (0,0): row 0 is type 0, column 0 is class 0 */
    R[0]--;
    C[0]--;
    res += A110956_blockperm(R, C);

    return res;
}
