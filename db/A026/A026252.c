/*
 * A026252  a(n) = (1/2)*(s(n) + 1), where s(n) is the n-th odd number in
 *          A026250. Also a(n) = position of n in A026252.
 * https://oeis.org/A026252
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (s(n)+1)/2, where s(n) is the n-th odd term of A026250;
 *            computed by scanning A026250 and counting odd terms
 * Range:     u8 n <= 53, u16 n <= 59, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 59 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static inline uint64_t A026250_isqrt(unsigned __int128 x)
{
    uint64_t low = 0, high = (uint64_t)1 << 63, ans = 0;
    while (low <= high) {
        uint64_t mid = low + ((high - low) >> 1);
        unsigned __int128 msq = (unsigned __int128)mid * mid;
        if (msq <= x) {
            ans = mid;
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return ans;
}

static inline uint64_t A026250_beatty_s(idx_t k)
{
    unsigned __int128 val = (unsigned __int128)k * k;
    val <<= 1;
    return A026250_isqrt(val);
}

static inline idx_t A026250_find_k_in_s(idx_t n)
{
    idx_t low = 1, high = n;
    while (low <= high) {
        idx_t mid = low + ((high - low) >> 1);
        uint64_t s = A026250_beatty_s(mid);
        if (s == n) return mid;
        if (s < n) low = mid + 1;
        else high = mid - 1;
    }
    return 0;
}

static inline idx_t A026250_find_k_in_t(idx_t n)
{
    idx_t low = 1, high = n;
    while (low <= high) {
        idx_t mid = low + ((high - low) >> 1);
        uint64_t s = A026250_beatty_s(mid);
        unsigned __int128 t = (unsigned __int128)2 * mid + s;
        if (t == n) return mid;
        if (t < n) low = mid + 1;
        else high = mid - 1;
    }
    return 0;
}

static seq_t A026250_a(idx_t n)
{
    idx_t k = A026250_find_k_in_s(n);
    if (k != 0) {
        unsigned __int128 val = (unsigned __int128)2 * k + n;
        return (seq_t)val;
    }
    k = A026250_find_k_in_t(n);
    return (seq_t)A026250_beatty_s(k);
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t m;
    for (m = 1;; m++) {
        seq_t v = A026250_a(m);
        if ((v & 1) == 1) {
            count++;
            if (count == n) {
                return (v + 1) / 2;
            }
        }
    }
}
