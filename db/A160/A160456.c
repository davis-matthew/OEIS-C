/*
 * A160456  Number of triangles that can be built from rods with lengths
 *          1,2,...,n by using and concatenating not necessarily all rods.
 * https://oeis.org/A160456
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = A001400(n*(n+1)/2 - 3) - 11 - A133872(n+1) for n >= 8;
 *            for 3 <= n <= 7 the code searches every assignment of rods 1..n
 *            to the three sides (or to no side) and counts the distinct
 *            triangles found. A001400(k) = round(((k+4)^3 + 3*(k+4)^2 -
 *            9*(k+4)*((k+4) mod 2))/144) is evaluated by writing m...
 * Range:     u8 n <= 7, u16 n <= 19, u32 n <= 130, u64 n <= 5262,
 *            u128 n <= 5262, big any n
 * Validated: full, pass, 5260 terms through n = 5262 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A160456_A001400(seq_t k) {
    seq_t m = k + 4;
    seq_t q = m / 12;
    long long r = (long long)(m % 12);
    long long p = r & 1;
    long long g4 = (r * r + 2 * r - 3 * p) / 4;          /* exact: r^2+2r-3p is divisible by 8 */
    long long c = r * r * r + 3 * r * r - 9 * r * p + 72; /* 0 < c < 1700 */
    seq_t res = 12 * q * q * q;
    res += q * q * (seq_t)(3 * (r + 1));
    res += q * (seq_t)g4;
    res += (seq_t)(c / 144);
    return res;
}

static seq_t A160456_A133872(idx_t k) {
    return (seq_t)(((k >> 1) + 1) & 1);
}

seq_t a(idx_t n) {
    if (n < 3) return 0;
    if (n >= 8) {
        seq_t N = (seq_t)n;
        seq_t t = N * (N + 1) / 2 - 3;
        return A160456_A001400(t) - 11 - A160456_A133872(n + 1);
    }
    int k = (int)n;
    static unsigned char seen[30][30][30];
    for (int i = 0; i < 30; i++)
        for (int j = 0; j < 30; j++)
            for (int l = 0; l < 30; l++) seen[i][j][l] = 0;
    long long total = 1;
    for (int i = 0; i < k; i++) total *= 4;
    int count = 0;
    for (long long mask = 0; mask < total; mask++) {
        long long x = mask;
        int s[3] = {0, 0, 0};
        for (int r = 1; r <= k; r++) {
            int d = (int)(x & 3);
            x >>= 2;
            if (d < 3) s[d] += r;
        }
        int t;
        if (s[0] < s[1]) { t = s[0]; s[0] = s[1]; s[1] = t; }
        if (s[1] < s[2]) { t = s[1]; s[1] = s[2]; s[2] = t; }
        if (s[0] < s[1]) { t = s[0]; s[0] = s[1]; s[1] = t; }
        if (s[2] > 0 && s[1] + s[2] > s[0] && !seen[s[0]][s[1]][s[2]]) {
            seen[s[0]][s[1]][s[2]] = 1;
            count++;
        }
    }
    return (seq_t)count;
}
