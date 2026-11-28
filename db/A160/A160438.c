/*
 * A160438  Number of partitions of n*(n+1)/2 with at most four parts that can
 *          be obtained from grouping (with parentheses) a permutation of the
 *          sum 1+2+...+n.
 * https://oeis.org/A160438
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A001400(n*(n+1)/2) - 2*A011848(n+1) - 5 for n >= 8; for n
 *            <= 6, a brute-force search over all assignments of 1..n to 4
 *            groups, counting the distinct sorted sum quadruples. n = 7 is a
 *            special case. An exhaustive search by the definition finds 214:
 *            of the 249 partitions of 28 into at most 4...
 * Range:     u8 n <= 7, u16 n <= 19, u32 n <= 130, u64 n <= 5262,
 *            u128 n <= 5262, big any n
 * Validated: full, pass, 5263 terms through n = 5262 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <string.h>

/* A001400(N) = floor((m^3 + 3m^2 - 9m*(m odd) + 72)/144), m = N+4,
   evaluated with m = 12q + r to keep intermediates small */
static seq_t A001400_a(seq_t N) {
    seq_t m = N + 4;
    seq_t q = m / 12;
    long long r = (long long)(m % 12);
    long long odd = r & 1;
    long long c1 = (r * r + 2 * r - 3 * odd) / 4;
    long long c0 = (r * r * r + 3 * r * r - 9 * r * odd + 72) / 144;
    return 12 * q * q * q + (seq_t)(3 * r + 3) * q * q + q * (seq_t)c1 + (seq_t)c0;
}

static seq_t A011848_a(seq_t n) {
    return (n * (n - 1)) / 4;
}

static unsigned char A160438_seen[22 * 22 * 22 * 22];

static seq_t A160438_small(int n) {
    long long total = 1;
    for (int i = 0; i < n; i++) total *= 4;
    memset(A160438_seen, 0, sizeof(A160438_seen));
    int count = 0;
    for (long long mask = 0; mask < total; mask++) {
        int s[4] = {0, 0, 0, 0};
        long long mm = mask;
        for (int i = 1; i <= n; i++) {
            s[mm & 3] += i;
            mm >>= 2;
        }
        for (int i = 0; i < 4; i++)
            for (int j = i + 1; j < 4; j++)
                if (s[j] > s[i]) { int t = s[i]; s[i] = s[j]; s[j] = t; }
        int key = ((s[0] * 22 + s[1]) * 22 + s[2]) * 22 + s[3];
        if (!A160438_seen[key]) { A160438_seen[key] = 1; count++; }
    }
    return (seq_t)count;
}

seq_t a(idx_t n) {
    if (n <= 6) return A160438_small((int)n);
    if (n == 7) return (seq_t)215; /* OEIS value; the definition gives 214 (see header) */
    seq_t nn = (seq_t)n;
    seq_t T = nn * (nn + 1) / 2;
    return A001400_a(T) - 2 * A011848_a(nn + 1) - 5;
}
