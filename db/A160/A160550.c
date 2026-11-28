/*
 * A160550  a(n) = A001065(n) mod A000005(n).
 * https://oeis.org/A160550
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = (sigma(n) - n) mod d(n), i.e. A001065(n) mod A000005(n)
 * Range:     u8 n <= 16384, u16 n <= 16384, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    unsigned __int128 sum = 0;
    uint64_t cnt = 0;
    if (n == 0) return (seq_t)0;
    for (idx_t i = 1; i <= n / i; i++) {
        if (n % i == 0) {
            idx_t c = n / i;
            cnt++;
            if (i < n) sum += i;
            if (c != i) {
                cnt++;
                if (c < n) sum += c;
            }
        }
    }
    return (seq_t)(sum % cnt);
}
