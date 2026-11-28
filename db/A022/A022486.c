/*
 * A022486  Number of 3's in n-th term of A022482.
 * https://oeis.org/A022486
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = number of 3's in decimal expansion of A022482(n);
 *            A022482: b(1) = 2, b(n+1) = describe b(n) read from the right
 *            (run length then digit, runs taken right to left)
 * Range:     u8 n <= 23, u16 n <= 43, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    char *prev = (char *)malloc(2);
    if (!prev) return 0;
    prev[0] = '2';
    prev[1] = '\0';
    size_t prev_len = 1;

    for (idx_t i = 2; i <= n; ++i) {
        size_t alloc_size = prev_len * 2 + 32;
        char *curr = (char *)malloc(alloc_size);
        if (!curr) {
            free(prev);
            return 0;
        }
        size_t out = 0;
        size_t pos = prev_len;
        while (pos > 0) {
            char d = prev[pos - 1];
            size_t cnt = 1;
            pos--;
            while (pos > 0 && prev[pos - 1] == d) {
                cnt++;
                pos--;
            }
            char tmp[32];
            size_t k = 0;
            while (cnt) {
                tmp[k++] = (char)('0' + (cnt % 10));
                cnt /= 10;
            }
            while (k > 0) curr[out++] = tmp[--k];
            curr[out++] = d;
        }
        curr[out] = '\0';
        free(prev);
        prev = curr;
        prev_len = out;
    }

    unsigned long long c = 0;
    for (size_t j = 0; j < prev_len; ++j)
        if (prev[j] == '3') c++;
    free(prev);
    return (seq_t)c;
}
