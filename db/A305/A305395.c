/*
 * A305395  Records in A073053 starting from a(1).
 * https://oeis.org/A305395
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th record of A073053(m) over m>=1 (A073053 =
 *            concat(#even,#odd,#digits)); computed by scanning digit-count t
 *            and candidate odd counts o=10^k, then o=0
 * Range:     u8 n <= 5, u16 n <= 28, u32 n <= 1015, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A305395_len(idx_t x)
{
    int l = 1;
    while (x >= 10) { x /= 10; l++; }
    return l;
}

static seq_t A305395_p10(int k)
{
    seq_t r = 1;
    for (int i = 0; i < k; i++) r *= 10;
    return r;
}

static seq_t A305395_val(idx_t e, idx_t o, idx_t t)
{
    int lo = A305395_len(o);
    int lt = A305395_len(t);
    return (seq_t)e * A305395_p10(lo + lt) + (seq_t)o * A305395_p10(lt) + (seq_t)t;
}

seq_t a(idx_t n)
{
    seq_t best = 0;
    idx_t count = 0;
    for (idx_t t = 1; ; t++) {
        /* candidates in increasing order of minimal m with t digits:
           o = 1, 10, 100, ... (<= t), then o = 0 */
        idx_t o = 1;
        for (;;) {
            if (o > t) break;
            seq_t v = A305395_val(t - o, o, t);
            if (v > best) {
                best = v;
                count++;
                if (count == n) return best;
            }
            if (o > (idx_t)(~(idx_t)0) / 10) break;
            o *= 10;
        }
        seq_t v = A305395_val(t, 0, t);
        if (v > best) {
            best = v;
            count++;
            if (count == n) return best;
        }
    }
}
