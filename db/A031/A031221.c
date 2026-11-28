/*
 * A031221  Position of n-th 1 in A031219.
 * https://oeis.org/A031221
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 1 in the base-5 Champernowne
 *            digit string A031219 (1,2,3,4,10,11,12,...). Found by a linear
 *            scan over the integers, counting the 1s in each base-5
 *            representation
 * Range:     u8 n <= 56, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    unsigned long long target = (unsigned long long)n;
    unsigned long long count = 0;   /* 1s seen so far */
    unsigned long long pos = 0;     /* digits consumed so far */
    for (unsigned long long m = 1;; m++) {
        unsigned char d[40];
        int L = 0;
        unsigned long long x = m;
        int c = 0;
        while (x > 0) {
            d[L] = (unsigned char)(x % 5ULL);
            if (d[L] == 1) c++;
            x /= 5ULL;
            L++;
        }
        if (count + (unsigned long long)c < target) {
            count += (unsigned long long)c;
            pos += (unsigned long long)L;
        } else {
            for (int i = L - 1; i >= 0; i--) {
                pos++;
                if (d[i] == 1) {
                    count++;
                    if (count == target) return (seq_t)pos;
                }
            }
        }
    }
}
