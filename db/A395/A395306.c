/*
 * A395306  Distinct values of A162439, in order of appearance, preceded by 0
 *          and with offset 0.
 * https://oeis.org/A395306
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, look
 * Formula:   a(0)=0; for n>=1, a(n) = A162439(A333256(n+1)). Equivalently
 *            a(n) is the sum of 2^(d-1) over the parts d of the n-th strict
 *            partition, taking partitions by total s = 1,2,3,... and, within
 *            each s, in reverse-lexicographic order. This is found by direct
 *            enumeration
 * Range:     u8 n <= 24, u16 n <= 168, u32 n <= 2764, u64 n <= 11382,
 *            u128 n <= 11382, big any n
 * Validated: full, pass, 11383 terms through n = 11382 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

typedef struct {
    idx_t cnt;
    idx_t target;
    seq_t result;
} A395306_ctx;

static seq_t A395306_pow2(idx_t e)
{
    seq_t p = 1;
    for (idx_t i = 0; i < e; ++i) p *= 2;
    return p;
}

static bool A395306_dfs(A395306_ctx *c, idx_t rem, idx_t maxpart, seq_t m)
{
    if (rem == 0) {
        ++c->cnt;
        if (c->cnt == c->target) {
            c->result = m;
            return true;
        }
        return false;
    }
    idx_t start = maxpart < rem ? maxpart : rem;
    for (idx_t part = start; part >= 1; --part) {
        idx_t r = rem - part;
        if (r == 0 || (part - 1) * part / 2 >= r) {
            if (A395306_dfs(c, r, part - 1, m + A395306_pow2(part - 1)))
                return true;
        }
    }
    return false;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    A395306_ctx c;
    c.cnt = 0;
    c.target = n;
    c.result = 0;
    for (idx_t s = 1;; ++s) {
        if (A395306_dfs(&c, s, s, (seq_t)0))
            return c.result;
    }
}
