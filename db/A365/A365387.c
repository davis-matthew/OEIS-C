/*
 * A365387  a(n) = A331410(n) * A331410(A163511(n)).
 * https://oeis.org/A365387
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A331410(n) * A331410(A163511(n)), where A331410(k) counts
 *            iterations of k -> k + k/lpf(k) until a power of 2 is reached
 * Range:     u8 n <= 16494, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static const int A365387_pr[20] = {
    2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67, 71
};

static seq_t A365387_A331410(idx_t n)
{
    unsigned __int128 k = (unsigned __int128)n;
    seq_t cnt = 0;
    if (k <= 1) return 0;
    for (;;) {
        if ((k & (k - 1)) == 0) break;
        unsigned __int128 m = k;
        unsigned __int128 p = 1;
        while ((m & 1) == 0) m >>= 1;
        if (m > 1) p = 0;
        if (p == 0) {
            unsigned __int128 d;
            p = 1;
            for (d = 3; d * d <= m; d += 2) {
                if (m % d == 0) {
                    p = d;
                    while (m % d == 0) m /= d;
                }
            }
            if (m > 1) p = m;
        }
        k += k / p;
        ++cnt;
    }
    return cnt;
}

static seq_t A365387_A365385(idx_t n)
{
    int ex[20];
    int i;
    for (i = 0; i < 20; ++i) ex[i] = 0;
    if (n == 0) return 0;

    int cnt = 0;
    int prev = 0, bitpos = 1;
    idx_t tmp = n;
    while (tmp) {
        if (tmp & 1) {
            if (cnt >= 20) return 0;
            ex[cnt] += bitpos - prev - 1;
            prev = bitpos;
            ++cnt;
        }
        ++bitpos;
        tmp >>= 1;
    }
    ex[cnt - 1] += 1;

    seq_t steps = 0;
    for (;;) {
        int top = 19;
        while (top > 0 && ex[top] == 0) --top;
        if (top == 0) break;
        int p = A365387_pr[top];
        ex[top]--;
        int m = p + 1;
        for (i = 0; i < 20 && m > 1; ++i) {
            while (m % A365387_pr[i] == 0) {
                m /= A365387_pr[i];
                ex[i]++;
            }
        }
        ++steps;
    }
    return steps;
}

seq_t a(idx_t n)
{
    seq_t x = A365387_A331410(n);
    if (x == 0) return 0;
    return x * A365387_A365385(n);
}
