/*
 * A182580  Position of first occurrence of n in A182576.
 * https://oeis.org/A182580
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least m >= 0 with A182576(m) = n, i.e. the Zeckendorf
 *            representation of m^2 has exactly n ones. Search: m^2 must be at
 *            least F(2n+1)-1 (the smallest number with n Zeckendorf ones), so
 *            the scan starts at isqrt(F(2n+1)-1); each m^2 is decomposed
 *            greedily, stopping early as soon as the remain...
 * Range:     u8 n <= 10, u16 n <= 22, u32 n <= 38, u64 n <= 38, u128 n <= 38,
 *            big any n
 * Validated: partial, pass, 39 terms through n = 38 (2026-11-21)
 * Helpers:   isqrt_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/isqrt_u64.h"

#define A182580_NF 92
#define A182580_MAXN 64

static uint64_t A182580_fib[A182580_NF]; /* fib[i] = F(i+2): 1,2,3,5,... */
static int A182580_fib_ready = 0;
static uint64_t A182580_memo[A182580_MAXN];
static unsigned char A182580_have[A182580_MAXN];

static void A182580_init(void)
{
    int i;
    A182580_fib[0] = 1;
    A182580_fib[1] = 2;
    for (i = 2; i < A182580_NF; i++)
        A182580_fib[i] = A182580_fib[i - 1] + A182580_fib[i - 2];
    A182580_fib_ready = 1;
}

/* Does sq (with fib[top] <= sq < fib[top+1]) have exactly n Zeckendorf ones? */
static int A182580_has(uint64_t sq, int top, int n)
{
    int c = 0;
    int i = top;
    while (i >= 0) {
        if (c + (i + 2) / 2 < n) return 0;
        if (A182580_fib[i] <= sq) {
            sq -= A182580_fib[i];
            c++;
            if (c > n) return 0;
            if (sq == 0) break;
            i -= 2;
        } else {
            i--;
        }
    }
    return c == n;
}

static uint64_t A182580_search(int n)
{
    uint64_t lo, m;
    int top;
    if (n == 0) return 0;
    if (2 * n - 1 >= A182580_NF) return 0;
    lo = A182580_fib[2 * n - 1] - 1;      /* F(2n+1) - 1 */
    m = isqrt_u64(lo);
    top = 0;
    for (;; m++) {
        uint64_t sq;
        if (m >= (uint64_t)4294967296ULL) return 0; /* m^2 would overflow */
        sq = m * m;
        while (top + 1 < A182580_NF && A182580_fib[top + 1] <= sq) top++;
        if (sq == 0) continue;
        if (A182580_has(sq, top, n)) return m;
    }
}

seq_t a(idx_t n)
{
    if (!A182580_fib_ready) A182580_init();
    if (n >= A182580_MAXN) return (seq_t)0;
    if (!A182580_have[n]) {
        A182580_memo[n] = A182580_search((int)n);
        A182580_have[n] = 1;
    }
    return (seq_t)A182580_memo[n];
}
