/*
 * A143213  Triangle T(n,m) read by rows: Gray code of A060187(n, k) (decimal
 *          representation), 1 <= k <= n, n >= 1.
 * https://oeis.org/A143213
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = Gray(T(r,k) mod 1024), where n = r*(r-1)/2 + k, 1 <= k <=
 *            r, Gray(x) = x XOR floor(x/2), and T = A060187 (type-B Eulerian
 *            numbers): T(r,1) = T(r,r) = 1, T(r,k) = (2r-2k+1)*T(r-1,k-1) +
 *            (2k-1)*T(r-1,k). (The OEIS terms take the Gray code of the low
 *            10 binary digits of T(r,k).)
 * Range:     u8 n <= 17, u16 n <= 1275, u32 n <= 1275, u64 n <= 1275,
 *            u128 n <= 1275, big any n
 * Validated: full, pass, 1275 terms through n = 1275 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

seq_t a(idx_t n)
{
    if (n < 1) return 0;

    idx_t r = 1;
    while ((unsigned __int128)r * (r + 1) / 2 < n)
        ++r;
    idx_t k = n - (idx_t)((unsigned __int128)r * (r - 1) / 2);

    uint32_t *row = (uint32_t *)malloc(sizeof(uint32_t) * (size_t)(r + 2));
    if (!row) abort();
    for (idx_t j = 0; j <= r + 1; ++j) row[j] = 0;
    row[1] = 1;

    for (idx_t i = 2; i <= r; ++i) {
        /* update in place from right to left so row[j-1] is still the old value */
        row[i] = 1;
        for (idx_t j = i - 1; j >= 2; --j) {
            uint64_t c1 = (uint64_t)((2 * i - 2 * j + 1) & 1023u);
            uint64_t c2 = (uint64_t)((2 * j - 1) & 1023u);
            row[j] = (uint32_t)((c1 * row[j - 1] + c2 * row[j]) & 1023u);
        }
        row[1] = 1;
    }

    uint32_t v = row[k] & 1023u;
    free(row);
    uint32_t g = v ^ (v >> 1);
    return (seq_t)g;
}
