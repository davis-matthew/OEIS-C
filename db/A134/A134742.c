/*
 * A134742  Numbers whose square is a permutational number A134640.
 * https://oeis.org/A134742
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = sqrt(A134741(n)); search over m = 0,1,2,...: m^2 is a
 *            permutational number (its digits in base k, with at most one
 *            leading zero, are exactly 0..k-1)
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 126, u64 n <= 261, u128 n <= 261,
 *            big any n
 * Validated: full, pass, 261 terms through n = 261 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

/* returns -1 if v needs more than k digits in base k, 1 if v is a permutation of 0..k-1 (leading 0 allowed), else 0 */
static int A134742_test(seq_t v, int k)
{
    unsigned char seen[256];
    int i, cnt = 0;
    bool dup = false;
    if (k < 2 || k > 255) return 0;
    for (i = 0; i < k; i++) seen[i] = 0;
    seq_t t = v;
    while (t > 0) {
        int d = (int)(t % (seq_t)k);
        t /= (seq_t)k;
        cnt++;
        if (cnt > k) return -1;
        if (seen[d]) dup = true;
        seen[d] = 1;
    }
    if (dup) return 0;
    if (cnt == k) return 1;
    if (cnt == k - 1 && !seen[0]) return 1;
    return 0;
}

seq_t a(idx_t n)
{
    static idx_t cn = 0;
    static idx_t cm = 0;
    idx_t m, count;
    int k0 = 2;

    if (n == 1) return (seq_t)0;
    if (cn > 0 && n >= cn) {
        m = cm + 1;
        count = cn;
    } else {
        m = 1;
        count = 1;
    }
    for (;; m++) {
        seq_t v = (seq_t)m * (seq_t)m;
        int r;
        while ((r = A134742_test(v, k0)) == -1) k0++;
        if (r != 1) r = A134742_test(v, k0 + 1) == 1 ? 1 : 0;
        if (r == 1) {
            count++;
            if (count == n) {
                cn = count;
                cm = m;
                return (seq_t)m;
            }
        }
    }
}
