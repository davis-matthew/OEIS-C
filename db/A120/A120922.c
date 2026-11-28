/*
 * A120922  Main diagonal of triangle A120919 (cascadence of (1+x)^3); a(n) =
 *          A120919(n,n) for n>=0.
 * https://oeis.org/A120922
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = F((3n^2+n)/2), where F is the flattened triangle A120919
 *            satisfying F = concatenation over r>=0 of conv(row r,
 *            [1,3,3,1]), row r = F[(3r^2-r)/2 .. (3r^2-r)/2+3r], F(0)=1
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 11, u64 n <= 20, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 20 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t *F_arr = NULL;
static size_t F_cnt = 0, F_cap = 0;
static size_t cur_r = 0;

static size_t row_start_(size_t r) { return (3 * r * r - r) / 2; }
static size_t conv_start_(size_t r) { return (3 * r * r + 5 * r) / 2; }

static void extend_to(size_t need)
{
    if (need > F_cap) {
        size_t nc = F_cap ? F_cap : 64;
        while (nc < need) nc <<= 1;
        F_arr = mem_resize(seq_t, F_arr, nc);
        F_cap = nc;
    }
    if (F_cnt == 0) {
        F_arr[0] = 1;
        F_cnt = 1;
    }
    static const int coeff[4] = {1, 3, 3, 1};
    while (F_cnt < need) {
        size_t i = F_cnt;
        while (conv_start_(cur_r + 1) <= i) cur_r++;
        size_t r = cur_r;
        size_t j = i - conv_start_(r);
        size_t s = row_start_(r);
        seq_t val = 0;
        for (size_t k = 0; k < 4; ++k) {
            if (j < k) break;
            size_t m = j - k;
            if (m <= 3 * r)
                val += F_arr[s + m] * (seq_t)coeff[k];
        }
        F_arr[i] = val;
        F_cnt++;
    }
}

seq_t a(idx_t n)
{
    size_t nn = (size_t)n;
    size_t idx = (3 * nn * nn + nn) / 2;
    extend_to(idx + 1);
    return F_arr[idx];
}
