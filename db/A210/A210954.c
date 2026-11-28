/*
 * A210954  Triangle read by rows which arises from A210944 in the same way as
 *          A175003 arises from A195310. Column k starts at row A195818(k).
 * https://oeis.org/A210954
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, tabf
 * Formula:   T(r,k) = s(k)*c(r - g(k)) with g(k) = A195818(k) =
 *            (3k(k+1)+(2k+1)(-1)^k-1)/2, s(k) = +1 for k = 1,2,5,6,... and -1
 *            for k = 3,4,7,8,...; c(0) = 1, c(m) = Sum_{k>=1, g(k)<=m}
 *            s(k)*c(m-g(k)) (so row sums equal the leftmost term of the next
 *            row); a(n) reads the rows of T
 * Range:     i8 n <= 80, i16 n <= 80, i32 n <= 80, i64 n <= 80, i128 n <= 80,
 *            big any n
 * Validated: partial, pass, 80 terms through n = 80 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t *A210954_c = NULL;
static size_t A210954_cap = 0;
static size_t A210954_len = 0;

static idx_t A210954_g(idx_t k)
{
    idx_t t = 3 * k * (k + 1);
    if ((k & 1ULL) == 0)
        t += 2 * k + 1;
    else
        t -= 2 * k + 1;
    t -= 1;
    return t / 2;
}

static int A210954_s(idx_t k)
{
    return (((k - 1) / 2) & 1ULL) ? -1 : 1;
}

static void A210954_ensure(idx_t m)
{
    if (A210954_len == 0) {
        A210954_cap = 16;
        A210954_c = mem_new(seq_t, A210954_cap);
        A210954_c[0] = 1;
        A210954_len = 1;
    }
    if (A210954_len > (size_t)m) return;
    if (A210954_cap < (size_t)m + 1) {
        size_t nc = A210954_cap;
        while (nc < (size_t)m + 1) nc <<= 1;
        A210954_c = mem_resize(seq_t, A210954_c, nc);
        A210954_cap = nc;
    }
    for (size_t j = A210954_len; j <= (size_t)m; ++j) {
        seq_t sum = 0;
        for (idx_t k = 1; A210954_g(k) <= (idx_t)j; ++k) {
            if (A210954_s(k) > 0)
                sum += A210954_c[j - (size_t)A210954_g(k)];
            else
                sum -= A210954_c[j - (size_t)A210954_g(k)];
        }
        A210954_c[j] = sum;
    }
    A210954_len = (size_t)m + 1;
}

seq_t a(idx_t n)
{
    idx_t cum = 0, r = 0, len = 0;
    for (;;) {
        ++r;
        while (A210954_g(len + 1) <= r) ++len;
        cum += len;
        if (cum >= n) break;
    }
    idx_t pos = n - (cum - len) - 1;
    idx_t k = pos + 1;
    A210954_ensure(r);
    seq_t v = A210954_c[(size_t)(r - A210954_g(k))];
    return A210954_s(k) > 0 ? v : -v;
}
