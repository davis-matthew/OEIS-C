/*
 * A167618  Convolution of A010054 with A052343.
 * https://oeis.org/A167618
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} A010054(k)*A052343(n-k) = number of (k,
 *            {i,j}) with T(k)+T(i)+T(j) = n, i<=j, T(m)=m(m+1)/2; computed by
 *            enumeration with two pointers
 * Range:     u8 n <= 93, u16 n <= 93, u32 n <= 93, u64 n <= 93, u128 n <= 93,
 *            big any n
 * Validated: partial, pass, 94 terms through n = 93 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>

static seq_t tri_tt(long long m)
{
    return ((seq_t)m * ((seq_t)m + 1)) / 2;
}

seq_t a(idx_t n)
{
    seq_t N = (seq_t)n;
    seq_t ans = 0;
    for (long long k = 0; ; k++) {
        seq_t tk = tri_tt(k);
        if (tk > N) break;
        seq_t r = N - tk;
        long long j = 0;
        while (tri_tt(j + 1) <= r) j++;
        long long i = 0;
        while (i <= j) {
            seq_t s = tri_tt(i) + tri_tt(j);
            if (s == r) { ans++; i++; j--; }
            else if (s < r) i++;
            else j--;
        }
    }
    return ans;
}
