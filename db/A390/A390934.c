/*
 * A390934  Least k such that n divides A001358(k) - A001358(j) for some 1 <=
 *          j < k.
 * https://oeis.org/A390934
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that two of the first k semiprimes A001358
 *            are congruent mod n; found by scanning semiprimes and tracking
 *            residues mod n
 * Range:     u8 n <= 229, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>

static int A390934_count_pf(seq_t num) {
    int count = 0;
    seq_t temp = num;
    while (temp % 2 == 0) {
        count++;
        temp /= 2;
        if (count > 2) return count;
    }
    for (seq_t d = 3; d * d <= temp; d += 2) {
        while (temp % d == 0) {
            count++;
            temp /= d;
            if (count > 2) return count;
        }
    }
    if (temp > 1) count++;
    return count;
}

seq_t a(idx_t n) {
    unsigned char *seen = (unsigned char *)calloc((size_t)n + 1, 1);
    seq_t result = 0;
    seq_t k = 0;
    seq_t mod = (seq_t)n;
    for (seq_t c = 4; ; c++) {
        if (A390934_count_pf(c) == 2) {
            k++;
            size_t r = (size_t)(unsigned long long)(c % mod);
            if (seen[r]) { result = k; break; }
            seen[r] = 1;
        }
    }
    free(seen);
    return result;
}
