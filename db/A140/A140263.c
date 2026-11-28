/*
 * A140263  Permutation of nonnegative integers obtained by interleaving
 *          A117967 and A117968.
 * https://oeis.org/A140263
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look, hear
 * Formula:   a(n) = A117967(A001057(n)); A001057(2k)=-k, A001057(2k+1)=k+1;
 *            A117967(m) = balanced ternary of m with digits -1 replaced by 2
 *            (negative m handled by negating digits)
 * Range:     u8 n <= 242, u16 n <= 2186, u32 n <= 2186, u64 n <= 2186,
 *            u128 n <= 2186, big any n
 * Validated: full, pass, 2187 terms through n = 2186 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    int neg = (n % 2 == 0);
    idx_t k = neg ? n / 2 : (n + 1) / 2;
    seq_t res = 0;
    seq_t p = 1;
    while (k != 0) {
        idx_t r = k % 3;
        int d; /* balanced digit of |m| */
        if (r == 0) d = 0;
        else if (r == 1) d = 1;
        else d = -1;
        k = k / 3 + (r == 2 ? 1 : 0);
        if (neg) d = -d;
        if (d == 1) res += p;
        else if (d == -1) res += p * 2;
        p *= 3;
    }
    return res;
}
