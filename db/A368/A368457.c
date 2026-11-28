/*
 * A368457  a(n) = 2*(Bacher(n) - sigma(n)) + n + 1 = 2*(A368207(n) -
 *          A000203(n)) + n + 1.
 * https://oeis.org/A368457
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = 2*(A368207(n) - sigma(n)) + n + 1, where A368207(n) is
 *            computed by Bacher(n) = Sum_{d|n, d*d<=n} s(d,n) +
 *            Sum_{k=1..floor(n/2)} Sum_{w|k, w*w<=k} Sum_{y|(n-k), y*y<=n-k}
 *            [k<y*w]*max(1,2*([w^2<k]+[y^2<n-k])), with s(d,n) = 2d-1 if
 *            d*d=n else 4d-2
 * Range:     i8 n <= 83, i16 n <= 10000, i32 n <= 10000, i64 n <= 10000,
 *            i128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

static seq_t A000203_sigma(uint64_t m)
{
    seq_t result = 1;
    uint64_t p;
    for (p = 2; p * p <= m; p += (p == 2 ? 1 : 2)) {
        if (m % p == 0) {
            seq_t term = 1;
            seq_t pw = 1;
            while (m % p == 0) {
                m /= p;
                pw *= (seq_t)p;
                term += pw;
            }
            result *= term;
        }
    }
    if (m > 1) {
        result *= ((seq_t)m + 1);
    }
    return result;
}

static size_t A368457_smalldivs(uint64_t m, uint64_t *out)
{
    size_t c = 0;
    uint64_t d;
    for (d = 1; d * d <= m; ++d) {
        if (m % d == 0) out[c++] = d;
    }
    return c;
}

static seq_t A368207_bacher(uint64_t N)
{
    static uint64_t dk[4096];
    static uint64_t dn[4096];
    uint64_t sum = 0;
    uint64_t d, k;
    for (d = 1; d * d <= N; ++d) {
        if (N % d != 0) continue;
        if (d * d == N) sum += 2 * d - 1;
        else sum += 4 * d - 2;
    }
    for (k = 1; k <= N / 2; ++k) {
        uint64_t NK = N - k;
        size_t nk = A368457_smalldivs(k, dk);
        size_t nn = A368457_smalldivs(NK, dn);
        size_t i, j;
        for (i = 0; i < nk; ++i) {
            uint64_t w = dk[i];
            unsigned f1 = (w * w < k) ? 1u : 0u;
            for (j = 0; j < nn; ++j) {
                uint64_t y = dn[j];
                unsigned flags;
                if (k >= y * w) continue;
                flags = f1 + ((y * y < NK) ? 1u : 0u);
                sum += (flags == 0) ? 1u : 2u * flags;
            }
        }
    }
    return (seq_t)sum;
}

seq_t a(idx_t n)
{
    seq_t b, s, nn;
    if (n == 0) return 0;
    b = A368207_bacher((uint64_t)n);
    s = A000203_sigma((uint64_t)n);
    nn = (seq_t)n;
    return 2 * (b - s) + nn + 1;
}
