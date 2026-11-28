/*
 * A342952  a(n) is the least term in A007602 such that the product of digits
 *          equals A342950(n) or 0 if no such number exists.
 * https://oeis.org/A342952
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = least term of A007602 whose digit product equals m =
 *            A342950(n), else 0; computed by search over digit multisets and
 *            per-length DP
 * Range:     u8 n <= 10, u16 n <= 17, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 47 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"

static void A342950_ensure(seq_t **arr, size_t *cap, size_t needed)
{
    if (*cap >= needed) return;
    size_t ncap = *cap ? *cap : 4;
    while (ncap < needed) ncap <<= 1;
    seq_t *tmp = mem_resize(seq_t, *arr, ncap);
    *arr = tmp;
    *cap = ncap;
}

static seq_t A342950_a(idx_t n)
{
    if (n == 0) return 0;
    static seq_t *smooth = NULL;
    static size_t smooth_cap = 0, smooth_len = 0;
    static idx_t i2 = 0, i3 = 0, i5 = 0, i7 = 0;
    static seq_t *valid = NULL;
    static size_t valid_cap = 0, valid_len = 0;
    if (smooth_len == 0) {
        A342950_ensure(&smooth, &smooth_cap, 4);
        smooth[0] = (seq_t)1;
        smooth_len = 1;
        i2 = i3 = i5 = i7 = 0;
        A342950_ensure(&valid, &valid_cap, 4);
        valid[0] = (seq_t)1;
        valid_len = 1;
    }
    if (valid_len >= n) return valid[n - 1];
    while (valid_len < n) {
        seq_t two = smooth[i2] * 2;
        seq_t three = smooth[i3] * 3;
        seq_t five = smooth[i5] * 5;
        seq_t seven = smooth[i7] * 7;
        seq_t next = two;
        if (three < next) next = three;
        if (five < next) next = five;
        if (seven < next) next = seven;
        A342950_ensure(&smooth, &smooth_cap, smooth_len + 1);
        smooth[smooth_len++] = next;
        if (next == two) ++i2;
        if (next == three) ++i3;
        if (next == five) ++i5;
        if (next == seven) ++i7;
        if (next % 10 != 0) {
            A342950_ensure(&valid, &valid_cap, valid_len + 1);
            valid[valid_len++] = next;
            if (valid_len == n) return next;
        }
    }
    return 0;
}

static long long s_M;
static int s_cur[10];     /* remaining counts, s_cur[1] = ones */
static int s_rad[10];     /* radix for digits 2..9 */
static unsigned char *s_memo;

static long long s_index(long long rem)
{
    long long idx = 0;
    int d;
    for (d = 2; d <= 9; d++) idx = idx * s_rad[d] + s_cur[d];
    idx = idx * (s_cur[1] + 1 > 0 ? 1 : 1);
    return idx * 0 + (idx);
}

static bool s_feas(int left, long long rem, long long ones_stride)
{
    long long idx;
    int d;
    if (left == 0) return rem == 0;
    idx = 0;
    for (d = 2; d <= 9; d++) idx = idx * s_rad[d] + s_cur[d];
    idx = (idx * ones_stride + s_cur[1]) * s_M + rem;
    if (s_memo[idx]) return s_memo[idx] == 2;
    {
        bool ok = false;
        for (d = 1; d <= 9 && !ok; d++) {
            if (!s_cur[d]) continue;
            s_cur[d]--;
            ok = s_feas(left - 1, (rem * 10 + d) % s_M, ones_stride);
            s_cur[d]++;
        }
        s_memo[idx] = ok ? 2 : 1;
        return ok;
    }
}

static int s_mc[10];
static int s_L;
static bool s_found;
static seq_t s_best;

static void s_try(void)
{
    int d, k = 0;
    long long total = 1, ones_stride, left;
    seq_t val;
    for (d = 2; d <= 9; d++) k += s_mc[d];
    if (k > s_L) return;
    for (d = 2; d <= 9; d++) { s_rad[d] = s_mc[d] + 1; total *= s_rad[d]; s_cur[d] = s_mc[d]; }
    s_cur[1] = s_L - k;
    ones_stride = s_cur[1] + 1;
    total = total * ones_stride * s_M;
    s_memo = (unsigned char *)calloc((size_t)total, 1);
    if (!s_memo) return;
    if (s_feas(s_L, 0, ones_stride)) {
        long long rem = 0;
        val = 0;
        for (left = s_L; left > 0; left--) {
            for (d = 1; d <= 9; d++) {
                long long nr;
                if (!s_cur[d]) continue;
                nr = (rem * 10 + d) % s_M;
                s_cur[d]--;
                if (s_feas((int)left - 1, nr, ones_stride)) {
                    val = val * 10 + d;
                    rem = nr;
                    break;
                }
                s_cur[d]++;
            }
        }
        if (!s_found || val < s_best) { s_best = val; s_found = true; }
    }
    free(s_memo);
    s_memo = NULL;
}

static void s_enum(int d, long long rest)
{
    if (d == 1) {
        if (rest == 1) s_try();
        return;
    }
    {
        int e = 0;
        long long r = rest;
        for (;;) {
            s_mc[d] = e;
            s_enum(d - 1, r);
            if (r % d) break;
            r /= d;
            e++;
        }
        s_mc[d] = 0;
    }
}

seq_t a(idx_t n)
{
    seq_t m = A342950_a(n);
    int L;
    if (n == 0) return 0;
    s_M = (long long)m;
    for (L = 1; L <= 40; L++) {
        s_L = L;
        s_found = false;
        s_best = 0;
        s_enum(9, s_M);
        if (s_found) return s_best;
    }
    return 0;
}
