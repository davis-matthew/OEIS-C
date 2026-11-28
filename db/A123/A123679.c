/*
 * A123679  a(n) = 2*n - A123088(n).
 * https://oeis.org/A123679
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2n - A123088(n) = n - L(n), a(1)=1, where L(n) is the
 *            largest integer <= n missing from A123088(1..n-1), A123088(n) =
 *            n + L(n); computed by direct simulation with a bitmap
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

static unsigned char *A123679_seen = NULL;
static size_t A123679_seen_cap = 0;
static uint32_t *A123679_res = NULL;
static size_t A123679_res_cap = 0;
static idx_t A123679_done = 0;

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;

    if (n > A123679_done) {
        size_t need_seen = (size_t)(2 * n + 2);
        if (need_seen > A123679_seen_cap) {
            size_t nc = A123679_seen_cap ? A123679_seen_cap : 16;
            while (nc < need_seen) nc <<= 1;
            unsigned char *t = (unsigned char *)realloc(A123679_seen, nc);
            if (!t) abort();
            memset(t + A123679_seen_cap, 0, nc - A123679_seen_cap);
            A123679_seen = t;
            A123679_seen_cap = nc;
        }
        size_t need_res = (size_t)n;
        if (need_res > A123679_res_cap) {
            size_t nc = A123679_res_cap ? A123679_res_cap : 16;
            while (nc < need_res) nc <<= 1;
            uint32_t *t = (uint32_t *)realloc(A123679_res, nc * sizeof(uint32_t));
            if (!t) abort();
            A123679_res = t;
            A123679_res_cap = nc;
        }
        for (idx_t i = A123679_done + 1; i <= n; ++i) {
            if (i == 1) {
                A123679_seen[1] = 1;
                A123679_res[0] = 1;
            } else {
                size_t c = (size_t)i;
                while (c > 0 && A123679_seen[c]) --c;
                size_t A = (size_t)i + c;
                A123679_seen[A] = 1;
                A123679_res[i - 1] = (uint32_t)((size_t)i - c);
            }
            A123679_done = i;
        }
    }
    return (seq_t)A123679_res[n - 1];
}
