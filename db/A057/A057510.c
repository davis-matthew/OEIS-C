/*
 * A057510  Permutation of natural numbers: rotations of the bottom branches
 *          of the rooted plane trees encoded by A014486 (to opposite
 *          direction of A057509).
 * https://oeis.org/A057510
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index in A014486 of the plane tree obtained from tree
 *            A014486(n) by moving its last root branch to the first position
 *            (inverse of A057509); computed by unranking/ranking Dyck words
 * Range:     u8 n <= 70, u16 n <= 70, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 70 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

#define A057510_M 74

static uint64_t A057510_W[A057510_M][A057510_M];
static uint64_t A057510_cat[37];
static bool A057510_ready = false;

static void A057510_init(void)
{
    int r, h;
    if (A057510_ready) return;
    for (r = 0; r < A057510_M; r++)
        for (h = 0; h < A057510_M; h++)
            A057510_W[r][h] = 0;
    A057510_W[0][0] = 1;
    for (r = 1; r < A057510_M; r++) {
        for (h = 0; h < A057510_M - 1; h++) {
            uint64_t v = A057510_W[r - 1][h + 1];
            if (h > 0) v += A057510_W[r - 1][h - 1];
            A057510_W[r][h] = v;
        }
    }
    for (r = 0; r < 37; r++)
        A057510_cat[r] = A057510_W[2 * r][0];
    A057510_ready = true;
}

seq_t a(idx_t n)
{
    int bits[90], nb[90];
    int k = 0, L, i, h, rem;
    uint64_t r = (uint64_t)n;
    uint64_t base = 0, rank = 0;

    A057510_init();

    while (k < 35 && r >= A057510_cat[k]) {
        r -= A057510_cat[k];
        base += A057510_cat[k];
        k++;
    }
    if (k == 0) return (seq_t)0;
    L = 2 * k;

    h = 0;
    for (i = 0; i < L; i++) {
        rem = L - i;
        uint64_t c = 0;
        if (h > 0) c = A057510_W[rem - 1][h - 1];
        if (h > 0 && r < c) {
            bits[i] = 0;
            h--;
        } else {
            r -= c;
            bits[i] = 1;
            h++;
        }
    }

    /* start of last top-level branch: last index where height before it is 0 */
    {
        int s = 0;
        h = 0;
        for (i = 0; i < L; i++) {
            if (h == 0) s = i;
            h += bits[i] ? 1 : -1;
        }
        int p = 0;
        for (i = s; i < L; i++) nb[p++] = bits[i];
        for (i = 0; i < s; i++) nb[p++] = bits[i];
    }

    h = 0;
    for (i = 0; i < L; i++) {
        rem = L - i;
        if (nb[i] == 1) {
            if (h > 0) rank += A057510_W[rem - 1][h - 1];
            h++;
        } else {
            h--;
        }
    }
    return (seq_t)(base + rank);
}
