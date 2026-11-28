/*
 * A030677  a(n) is the square root of A030676(n).
 * https://oeis.org/A030677
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = sqrt(A030676(n)); by search: smallest k>=1 with a square
 *            in [p*10^k, (p+1)*10^k - 1], p = n-th palindrome; a(n) =
 *            ceil(sqrt(p*10^k))
 * Range:     u8 n <= 4, u16 n <= 14, u32 n <= 365, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

static seq_t A030677_pow10(int e) {
    seq_t r = 1;
    while (e > 0) { r *= 10; e--; }
    return r;
}

static seq_t A030677_fsqrt(seq_t x) {
    if (x == 0) return 0;
    seq_t hi = 1;
    while (hi <= x / hi) hi <<= 1;
    seq_t lo = 0;
    /* invariant: lo*lo <= x < hi*hi */
    lo = hi >> 1;
    while (hi - lo > 1) {
        seq_t mid = lo + (hi - lo) / 2;
        if (mid <= x / mid) lo = mid; else hi = mid;
    }
    return lo;
}

static seq_t A030677_rev(seq_t x, int digits) {
    seq_t r = 0;
    for (int i = 0; i < digits; ++i) {
        r = r * 10 + x % 10;
        x /= 10;
    }
    return r;
}

static seq_t A030677_nth_pal(idx_t n) {
    idx_t rem = n;
    int L = 1;
    for (;;) {
        int half = (L + 1) / 2;
        idx_t cnt = 9;
        for (int i = 1; i < half; ++i) cnt *= 10;
        if (rem > cnt) { rem -= cnt; ++L; } else break;
    }
    int half = (L + 1) / 2;
    seq_t H = A030677_pow10(half - 1) + (seq_t)(rem - 1);
    if (L % 2 == 0)
        return H * A030677_pow10(half) + A030677_rev(H, half);
    return H * A030677_pow10(half - 1) + A030677_rev(H / 10, half - 1);
}

seq_t a(idx_t n) {
    seq_t p = A030677_nth_pal(n);
    seq_t tenk = 1;
    for (;;) {
        tenk *= 10;
        seq_t lower = p * tenk;
        seq_t upper = (p + 1) * tenk - 1;
        seq_t m = A030677_fsqrt(lower);
        if (m * m < lower) ++m;
        if (m <= A030677_fsqrt(upper)) return m;
    }
}
