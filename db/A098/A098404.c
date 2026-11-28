/*
 * A098404  Row sums of the triangle A097883.
 * https://oeis.org/A098404
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} T(n,k), where T(1,1)=1 and T(n,k) is the
 *            smallest positive integer not yet used that is coprime to both
 *            entries above it, T(n-1,k-1) and T(n-1,k) (only to those that
 *            exist). The triangle is built row by row, filling each row left
 *            to right
 * Range:     u8 n <= 7, u16 n <= 42, u32 n <= 42, u64 n <= 42, u128 n <= 42,
 *            big any n
 * Validated: partial, pass, 42 terms through n = 42 (2026-11-21)
 * Helpers:   gcd_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/gcd_u64.h"

static uint64_t *s_sums = NULL;   /* s_sums[r] = row sum of row r */
static size_t s_rows = 0;         /* rows computed so far */
static uint64_t *s_prev = NULL;   /* last computed row, 1-based */
static unsigned char *s_used = NULL;
static size_t s_cap = 0;
static uint64_t s_lo = 1;         /* smallest unused positive integer */

static int is_used(uint64_t m) {
    return m < s_cap && s_used[m];
}

static void mark_used(uint64_t m) {
    if (m >= s_cap) {
        size_t nc = s_cap ? s_cap : 1024;
        while (nc <= m) nc *= 2;
        s_used = (unsigned char *)realloc(s_used, nc);
        memset(s_used + s_cap, 0, nc - s_cap);
        s_cap = nc;
    }
    s_used[m] = 1;
    while (is_used(s_lo)) s_lo++;
}

static uint64_t find_entry(uint64_t x, uint64_t y) {
    uint64_t m;
    for (m = s_lo;; m++) {
        if (is_used(m)) continue;
        if (x != 0 && gcd_u64(m, x) != 1) continue;
        if (y != 0 && gcd_u64(m, y) != 1) continue;
        return m;
    }
}

static void extend_to(size_t n) {
    size_t r, k;
    if (s_rows == 0) {
        s_sums = (uint64_t *)malloc(2 * sizeof(uint64_t));
        s_prev = (uint64_t *)malloc(2 * sizeof(uint64_t));
        s_prev[1] = 1;
        mark_used(1);
        s_sums[1] = 1;
        s_rows = 1;
    }
    if (n <= s_rows) return;
    s_sums = (uint64_t *)realloc(s_sums, (n + 1) * sizeof(uint64_t));
    for (r = s_rows + 1; r <= n; r++) {
        uint64_t *cur = (uint64_t *)malloc((r + 1) * sizeof(uint64_t));
        uint64_t sum = 0;
        for (k = 1; k <= r; k++) {
            uint64_t above = (k <= r - 1) ? s_prev[k] : 0;
            uint64_t aleft = (k >= 2) ? s_prev[k - 1] : 0;
            uint64_t m = find_entry(above, aleft);
            mark_used(m);
            cur[k] = m;
            sum += m;
        }
        free(s_prev);
        s_prev = cur;
        s_sums[r] = sum;
        s_rows = r;
    }
}

seq_t a(idx_t n) {
    if (n < 1) return (seq_t)0;
    extend_to((size_t)n);
    return (seq_t)s_sums[n];
}
