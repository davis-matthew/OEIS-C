/*
 * A374188  Array read by ascending antidiagonals: b is a term of row A(a) if
 *          and only if K(a/b) != K(A374157(b)/a), where K denotes the
 *          Kronecker symbol (A372728), and a = 4*n - 1 for some n >= 1.
 * https://oeis.org/A374188
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   array read by ascending antidiagonals (row r = 4r-1 =: m, rows
 *            d..1 within antidiagonal d); row m lists even b with
 *            Kronecker(m/b) != Kronecker(A374157(b)/m), A374157(b) =
 *            (-1)^floor(b/2)*b; found by search
 * Range:     u8 n <= 66, u16 n <= 66, u32 n <= 66, u64 n <= 66, u128 n <= 66,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 66 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static int A374188_jac(uint64_t x, uint64_t n)
{
    int res = 1;
    x %= n;
    while (x != 0) {
        while ((x & 1) == 0) {
            x >>= 1;
            uint64_t r = n & 7;
            if (r == 3 || r == 5) res = -res;
        }
        uint64_t t = x; x = n; n = t;
        if ((x & 3) == 3 && (n & 3) == 3) res = -res;
        x %= n;
    }
    return (n == 1) ? res : 0;
}

static int A374188_test(uint64_t m, uint64_t b)
{
    /* Kronecker (m/b), m odd positive, b even */
    int e = 0;
    uint64_t o = b;
    while ((o & 1) == 0) { o >>= 1; e++; }
    int k1 = 1;
    if (e & 1) {
        uint64_t r = m & 7;
        k1 = (r == 1 || r == 7) ? 1 : -1;
    }
    k1 *= A374188_jac(m, o);
    /* Jacobi (A/m) */
    long long A = (long long)b;
    if (((b >> 1) & 1) != 0) A = -A;
    long long rr = A % (long long)m;
    if (rr < 0) rr += (long long)m;
    int k2 = A374188_jac((uint64_t)rr, m);
    return k1 != k2;
}

seq_t a(idx_t n)
{
    idx_t d = 1;
    while (d * (d + 1) / 2 < n) d++;
    idx_t j = n - d * (d - 1) / 2;
    idx_t row = d + 1 - j;
    uint64_t m = 4 * (uint64_t)row - 1;
    idx_t cnt = 0;
    uint64_t b = 0;
    while (cnt < j) {
        b += 2;
        if (A374188_test(m, b)) cnt++;
    }
    return (seq_t)b;
}
