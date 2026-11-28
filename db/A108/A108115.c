/*
 * A108115  Let B(x) = Sum_{i >= 0} A108336(i)*x^i; sequence gives
 *          coefficients of B(x)^2.
 * https://oeis.org/A108115
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   Let b(i) = A108336(i) (b(0)=1, b(i) in {0,1} chosen so that the
 *            coefficients of (Sum b(i)x^i)^2 mod 4 are all 1 or 2); a(n) =
 *            Sum_{i=0..n} b(i)*b(n-i)
 * Range:     u8 n <= 990, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned char *A108115_b = NULL;
static idx_t A108115_size = 0;
static idx_t A108115_cap = 0;

static void A108115_extend(idx_t n)
{
    if (A108115_cap < n + 1) {
        idx_t newcap = A108115_cap ? A108115_cap : 16;
        while (newcap < n + 1) newcap <<= 1U;
        A108115_b = (unsigned char *)realloc(A108115_b, (size_t)newcap);
        A108115_cap = newcap;
    }
    for (idx_t k = A108115_size; k <= n; ++k) {
        if (k == 0) { A108115_b[0] = 1; continue; }
        unsigned S0 = 0;
        idx_t i = 1, j = k - 1;
        while (i <= j) {
            if (i == j) {
                S0 = (S0 + A108115_b[i]) & 3U;
            } else {
                unsigned prod = A108115_b[i] & A108115_b[j];
                S0 = (S0 + (prod << 1)) & 3U;
            }
            ++i;
            --j;
        }
        A108115_b[k] = (S0 == 1 || S0 == 2) ? 0 : 1;
    }
    if (n + 1 > A108115_size) A108115_size = n + 1;
}

seq_t a(idx_t n)
{
    A108115_extend(n);
    unsigned long long cnt = 0;
    for (idx_t i = 0; i <= n; ++i)
        cnt += (unsigned)(A108115_b[i] & A108115_b[n - i]);
    return (seq_t)cnt;
}
