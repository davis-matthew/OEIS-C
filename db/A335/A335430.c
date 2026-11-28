/*
 * A335430  Square array where row n lists all numbers k for which A331410(k)
 *          = n, read by falling antidiagonals.
 * https://oeis.org/A335430
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   A(n,k) = (k+1)-th smallest x with A331410(x) = n, read by
 *            falling antidiagonals; computed by scanning x upward (row 0 =
 *            2^k)
 * Range:     u8 n <= 34, u16 n <= 77, u32 n <= 77, u64 n <= 77, u128 n <= 77,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 77 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <math.h>

#define A335430_LIM (1u << 20)
#define A335430_ROWS 256

static uint32_t *A335430_lp = NULL;

static void A335430_init(void)
{
    if (A335430_lp) return;
    A335430_lp = (uint32_t *)calloc(A335430_LIM + 1, sizeof(uint32_t));
    for (uint32_t p = 2; p <= A335430_LIM; p++) {
        if (A335430_lp[p] == 0) {
            for (uint32_t m = p; m <= A335430_LIM; m += p) A335430_lp[m] = p;
        }
    }
}

static uint64_t A335430_lpf(uint64_t x)
{
    if (x <= A335430_LIM) return A335430_lp[x];
    uint64_t best = 1;
    for (uint64_t d = 2; d * d <= x; d++) {
        while (x % d == 0) { best = d; x /= d; }
    }
    if (x > 1) best = x;
    return best;
}

static uint64_t A335430_steps(uint64_t x)
{
    uint64_t cnt = 0;
    while ((x & (x - 1)) != 0) {
        uint64_t p = A335430_lpf(x);
        x += x / p;
        cnt++;
    }
    return cnt;
}

static uint64_t *A335430_sol[A335430_ROWS];
static size_t A335430_cnt[A335430_ROWS];
static size_t A335430_cap[A335430_ROWS];
static uint64_t A335430_next[A335430_ROWS];

seq_t a(idx_t n)
{
    uint64_t t = (uint64_t)n;
    uint64_t d = (uint64_t)((sqrt(8.0 * (double)t + 1.0) - 1.0) / 2.0);
    while (d * (d + 1) / 2 > t) d--;
    while ((d + 1) * (d + 2) / 2 <= t) d++;
    uint64_t row = t - d * (d + 1) / 2;
    uint64_t col = d - row;

    if (row == 0) {
        seq_t r = 1;
        for (uint64_t i = 0; i < col; i++) r = r * 2;
        return r;
    }
    if (row >= A335430_ROWS) return 0;

    A335430_init();
    /* scan all rows' shared progress per row independently */
    while (A335430_cnt[row] <= col) {
        if (A335430_next[row] == 0) A335430_next[row] = 1;
        uint64_t x = A335430_next[row]++;
        if (A335430_steps(x) == row) {
            if (A335430_cnt[row] == A335430_cap[row]) {
                size_t nc = A335430_cap[row] ? A335430_cap[row] * 2 : 16;
                A335430_sol[row] = (uint64_t *)realloc(A335430_sol[row], nc * sizeof(uint64_t));
                A335430_cap[row] = nc;
            }
            A335430_sol[row][A335430_cnt[row]++] = x;
        }
    }
    return (seq_t)A335430_sol[row][col];
}
