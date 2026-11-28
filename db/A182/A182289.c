/*
 * A182289  Triangle read by rows. Let p be one of the parts of size
 *          A135010(n,k) in one of the partitions of n and S(n,k) = sum of all
 *          preceding parts to p in the mentioned partition of n. So T(n,k) =
 *          2*S(n,k) + A135010(n,k).
 * https://oeis.org/A182289
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   row n of A135010 has p(n-1) ones, then the parts (non-decreasing
 *            order) of each partition of n with no part 1, in lex order; T =
 *            2*S + part, where S = sum of the parts after it in its partition
 *            (a "1" has S = n-1, so T = 2n-1). Computed by direct enumeration
 * Range:     u8 n <= 72, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define A182289_MAXP 2000

static uint64_t A182289_p[A182289_MAXP + 1];
static bool A182289_pinit = false;

static void A182289_init(void)
{
    if (A182289_pinit) return;
    for (int i = 0; i <= A182289_MAXP; ++i) A182289_p[i] = 0;
    A182289_p[0] = 1;
    for (int k = 1; k <= A182289_MAXP; ++k)
        for (int i = k; i <= A182289_MAXP; ++i)
            A182289_p[i] += A182289_p[i - k];
    A182289_pinit = true;
}

static bool A182289_gen(idx_t *rem, seq_t *out, int sum, int min_part,
                        int *parts, int depth)
{
    if (sum == 0) {
        int suffix = 0;
        /* count positions from the front; compute suffix sums via total */
        int total = 0;
        for (int i = 0; i < depth; ++i) total += parts[i];
        suffix = total;
        for (int i = 0; i < depth; ++i) {
            suffix -= parts[i];
            if (--(*rem) == 0) {
                *out = (seq_t)2 * (seq_t)suffix + (seq_t)parts[i];
                return true;
            }
        }
        return false;
    }
    for (int part = min_part; part <= sum; ++part) {
        if (part != sum && 2 * part > sum) continue;
        parts[depth] = part;
        if (A182289_gen(rem, out, sum - part, part, parts, depth + 1))
            return true;
    }
    return false;
}

seq_t a(idx_t n)
{
    A182289_init();
    idx_t remaining = n;
    int parts[1100];
    for (int r = 1; r <= A182289_MAXP; ++r) {
        idx_t ones = (idx_t)A182289_p[r - 1];
        if (remaining <= ones)
            return (seq_t)2 * (seq_t)r - 1;
        remaining -= ones;
        seq_t value = 0;
        if (A182289_gen(&remaining, &value, r, 2, parts, 0))
            return value;
    }
    return 0;
}
