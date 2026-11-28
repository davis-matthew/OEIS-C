/*
 * A030405  Position of n-th 3 in A030401.
 * https://oeis.org/A030405
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 3 in the base-4 digit stream
 *            of the odd numbers 1,3,5,... (A030401). Computed by counting 3s
 *            per length block in closed form, then binary search within the
 *            block
 * Range:     u8 n <= 54, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 54 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* number of base-4 digits equal to 3 in all numbers in [0,x) */
static seq_t A030405_D(seq_t x)
{
    seq_t cnt = 0;
    seq_t p = 1;
    while (p <= x) {
        seq_t higher = x / (p * 4);
        seq_t cur = (x / p) % 4;
        seq_t rem = x % p;
        cnt += higher * p;
        if (cur == 3) cnt += rem;
        p *= 4;
    }
    return cnt;
}

/* number of 3s among the first j odd numbers of length L>=2 (q0 = 4^(L-2)) */
static seq_t A030405_F(seq_t j, seq_t q0)
{
    seq_t h = j / 2;
    seq_t r = j / 2;
    seq_t d0 = A030405_D(q0);
    seq_t res = r + 2 * (A030405_D(q0 + h) - d0);
    if (j % 2 == 1)
        res += A030405_D(q0 + h + 1) - A030405_D(q0 + h);
    return res;
}

seq_t a(idx_t n)
{
    seq_t k = (seq_t)n;
    if (k == 1) return 2;
    k -= 1;
    seq_t offset = 2; /* digits consumed before the current block */
    unsigned int L = 2;
    seq_t p, cnt, c;
    for (;; ++L) {
        p = ((seq_t)1) << (2 * (L - 2));
        cnt = 6 * p;
        c = 5 * p + (seq_t)(L - 2) * 3 * p / 2;
        if (k > c) {
            k -= c;
            offset += cnt * (seq_t)L;
        } else break;
    }
    seq_t low = p * 4;
    seq_t q0 = p;
    /* smallest j in [1,cnt] with F(j) >= k */
    seq_t lo = 1, hi = cnt;
    while (lo < hi) {
        seq_t mid = lo + (hi - lo) / 2;
        if (A030405_F(mid, q0) >= k) hi = mid;
        else lo = mid + 1;
    }
    seq_t j = lo;
    seq_t before = A030405_F(j - 1, q0);
    seq_t need = k - before; /* which 3 inside the number */
    seq_t m = low + 1 + 2 * (j - 1);
    seq_t pw = ((seq_t)1) << (2 * (L - 1));
    unsigned int d = 0;
    for (;; ++d) {
        seq_t dig = (m / pw) % 4;
        if (dig == 3) {
            if (need == 1) break;
            need -= 1;
        }
        pw /= 4;
    }
    return offset + (j - 1) * (seq_t)L + (seq_t)(d + 1);
}
