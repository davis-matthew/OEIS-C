/*
 * A072796  Self-inverse permutation of natural numbers induced by the Catalan
 *          bijection swapping the two leftmost subtrees in the general tree
 *          context of the parenthesizations encoded by A014486. See
 *          illustrations in the comments.
 * https://oeis.org/A072796
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index in A014486 of the Dyck word obtained from
 *            A014486(n) by swapping its first two top-level branches
 *            (unchanged if fewer than two); a(0)=0
 * Range:     u8 n <= 196, u16 n <= 196, u32 n <= 196, u64 n <= 196,
 *            u128 n <= 196, big any n
 * Validated: full, pass, 197 terms through n = 196 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

#define A072796_M 80

static uint64_t A072796_W[A072796_M][A072796_M];
static uint64_t A072796_cat[37];
static bool A072796_ready = false;

static void A072796_init(void)
{
    int r, h;
    if (A072796_ready) return;
    for (r = 0; r < A072796_M; r++)
        for (h = 0; h < A072796_M; h++)
            A072796_W[r][h] = 0;
    A072796_W[0][0] = 1;
    for (r = 1; r < A072796_M; r++) {
        for (h = 0; h < A072796_M - 1; h++) {
            uint64_t v = A072796_W[r - 1][h + 1];
            if (h > 0) v += A072796_W[r - 1][h - 1];
            A072796_W[r][h] = v;
        }
    }
    for (r = 0; r < 37; r++)
        A072796_cat[r] = A072796_W[2 * r][0];
    A072796_ready = true;
}

seq_t a(idx_t n)
{
    int bits[90], nb[90];
    int k = 0, L, i, h, rem;
    uint64_t r = (uint64_t)n;
    uint64_t base = 0, rank = 0;

    A072796_init();

    while (k < 36 && r >= A072796_cat[k]) {
        r -= A072796_cat[k];
        base += A072796_cat[k];
        k++;
    }
    if (k == 0) return (seq_t)0;
    L = 2 * k;

    h = 0;
    for (i = 0; i < L; i++) {
        rem = L - i;
        uint64_t c = 0;
        if (h > 0) c = A072796_W[rem - 1][h - 1];
        if (h > 0 && r < c) {
            bits[i] = 0;
            h--;
        } else {
            r -= c;
            bits[i] = 1;
            h++;
        }
    }

    int e1 = 0, e2 = 0;
    h = 0;
    for (i = 0; i < L; i++) {
        h += bits[i] ? 1 : -1;
        if (h == 0) { e1 = i + 1; break; }
    }
    if (e1 >= L) {
        for (i = 0; i < L; i++) nb[i] = bits[i];
    } else {
        h = 0;
        for (i = e1; i < L; i++) {
            h += bits[i] ? 1 : -1;
            if (h == 0) { e2 = i + 1; break; }
        }
        {
            int p = 0;
            for (i = e1; i < e2; i++) nb[p++] = bits[i];
            for (i = 0; i < e1; i++) nb[p++] = bits[i];
            for (i = e2; i < L; i++) nb[p++] = bits[i];
        }
    }

    h = 0;
    for (i = 0; i < L; i++) {
        rem = L - i;
        if (nb[i] == 1) {
            if (h > 0) rank += A072796_W[rem - 1][h - 1];
            h++;
        } else {
            h--;
        }
    }
    return (seq_t)(base + rank);
}
