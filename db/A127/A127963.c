/*
 * A127963  Number of 1's in A127962(n).
 * https://oeis.org/A127963
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, more
 * Formula:   a(n) = A000120(A000979(n)) = (p+1)/2 where p = A000978(n), since
 *            (2^p+1)/3 in binary is 1010...1011
 * Range:     u8 n <= 19, u16 n <= 34, u32 n <= 41, u64 n <= 41, u128 n <= 41,
 *            big any n
 * Validated: partial, pass, 41 terms through n = 41 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static const uint64_t A127963_exps[] = {
    3, 5, 7, 11, 13, 17, 19, 23, 31, 43, 61, 79, 101, 127, 167, 191, 199,
    313, 347, 701, 1709, 2617, 3539, 5807, 10501, 10691, 11279, 12391,
    14479, 42737, 83339, 95369, 117239, 127031, 138937, 141079, 267017,
    269987, 374321, 986191, 4031399, 13347311, 13372531
};

seq_t a(idx_t n) {
    idx_t count = (idx_t)(sizeof(A127963_exps) / sizeof(A127963_exps[0]));
    if (n < 1 || n > count) return 0;
    uint64_t p = A127963_exps[n - 1];
    return (seq_t)((p + 1) / 2);
}
