/*
 * A381627  Irregular table T(n, k), n >= 0, k = 1..A381625(n): the n-th row
 *          lists the numbers m such that A381624(m) = n.
 * https://oeis.org/A381627
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, tabf
 * Formula:   flat table; row r (r>=0) lists, in increasing order, the m with
 *            A381624(m)=r, where A381624(m)=Sum t_k*(2^(k+1)-1) over the
 *            base-3 digits t_k of m. Rows are found by a counting DP
 *            (A381625), then representations are enumerated and sorted
 * Range:     u8 n <= 178, u16 n <= 9890, u32 n <= 9890, u64 n <= 9890,
 *            u128 n <= 9890, big any n
 * Validated: full, pass, 9891 terms through n = 9890 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static void A381627_enum(uint64_t rem, int k, const uint64_t *mx, uint64_t mval,
                         uint64_t p3, uint64_t *out, size_t *cnt) {
    /* p3 = 3^k */
    if (k < 0) {
        if (rem == 0) out[(*cnt)++] = mval;
        return;
    }
    if (rem > mx[k]) return;
    uint64_t w = (((uint64_t)1) << (k + 1)) - 1;
    for (int t = 0; t <= 2; t++) {
        uint64_t tw = w * (uint64_t)t;
        if (tw > rem) break;
        A381627_enum(rem - tw, k - 1, mx, mval + (uint64_t)t * p3, p3 / 3, out, cnt);
    }
}

seq_t a(idx_t n) {
    uint64_t L = (uint64_t)n + 16;
    uint64_t row = 0, pos = 0;
    for (;;) {
        uint32_t *c = (uint32_t *)calloc((size_t)(L + 1), sizeof(uint32_t));
        c[0] = 1;
        for (int k = 0; k < 62; k++) {
            uint64_t w = (((uint64_t)1) << (k + 1)) - 1;
            if (w > L) break;
            for (uint64_t v = L; v >= w; v--) {
                uint32_t s = c[v] + c[v - w];
                if (v >= 2 * w) s += c[v - 2 * w];
                c[v] = s;
                if (v == w) break;
            }
        }
        uint64_t cum = 0;
        int found = 0;
        for (uint64_t r = 0; r <= L; r++) {
            if (cum + c[r] > (uint64_t)n) {
                row = r;
                pos = (uint64_t)n - cum;
                found = 1;
                break;
            }
            cum += c[r];
        }
        free(c);
        if (found) break;
        L *= 2;
    }

    uint64_t mx[40];
    uint64_t s = 0;
    for (int k = 0; k < 40; k++) {
        s += 2 * ((((uint64_t)1) << (k + 1)) - 1);
        mx[k] = s;
    }
    int top = 0;
    while (top < 38 && ((((uint64_t)1) << (top + 2)) - 1) <= row) top++;
    uint64_t p3 = 1;
    for (int i = 0; i < top; i++) p3 *= 3;

    size_t cap = 1 << 16;
    uint64_t *out = (uint64_t *)malloc(cap * sizeof(uint64_t));
    size_t cnt = 0;
    A381627_enum(row, top, mx, 0, p3, out, &cnt);
    /* insertion sort */
    for (size_t i = 1; i < cnt; i++) {
        uint64_t v = out[i];
        size_t j = i;
        while (j > 0 && out[j - 1] > v) {
            out[j] = out[j - 1];
            j--;
        }
        out[j] = v;
    }
    uint64_t res = out[pos];
    free(out);
    return (seq_t)res;
}
