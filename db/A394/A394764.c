/*
 * A394764  Maximum absolute difference over adjacent pairs in row n of
 *          A392091.
 * https://oeis.org/A394764
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = max_{1<=r<=ceil(L/2)} |U(n,2r-1)-U(n,2r)|, L=floor(log_2
 *            n), U(n,k)=T(n,k)=Sum_{2<=m<=n, bigomega(m)=k} (n-m+1) for k<=L,
 *            else 0 (sieve of bigomega)
 * Range:     u8 n <= 36, u16 n <= 66, u32 n <= 66, u64 n <= 66, u128 n <= 66,
 *            big any n
 * Validated: partial, pass, 65 terms through n = 66 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>

seq_t a(idx_t n)
{
    if (n < 2) return 0;

    int L = 0;
    {
        idx_t t = n;
        while (t > 1) { t >>= 1; ++L; }
    }

    size_t sz = (size_t)n + 1;
    uint32_t *spf = (uint32_t *)calloc(sz, sizeof(uint32_t));
    unsigned char *om = (unsigned char *)calloc(sz, 1);
    if (!spf || !om) {
        free(spf);
        free(om);
        return 0;
    }

    for (idx_t i = 2; i <= n; ++i) {
        if (spf[i] == 0) {
            spf[i] = (uint32_t)i;
            if (i <= n / i) {
                for (idx_t j = i * i; j <= n; j += i)
                    if (spf[j] == 0) spf[j] = (uint32_t)i;
            }
        }
    }

    seq_t cnt[72];
    seq_t sum[72];
    for (int k = 0; k < 72; ++k) { cnt[k] = 0; sum[k] = 0; }

    for (idx_t m = 2; m <= n; ++m) {
        om[m] = (unsigned char)(om[m / spf[m]] + 1);
        int k = om[m];
        cnt[k] += 1;
        sum[k] += (seq_t)m;
    }

    seq_t U[74];
    for (int k = 0; k < 74; ++k) U[k] = 0;
    for (int k = 1; k <= L; ++k)
        U[k] = ((seq_t)n + 1) * cnt[k] - sum[k];

    seq_t best = 0;
    for (int r = 1; 2 * r - 1 <= L; ++r) {
        seq_t x = U[2 * r - 1];
        seq_t y = U[2 * r];
        seq_t d = (x > y) ? (x - y) : (y - x);
        if (d > best) best = d;
    }

    free(spf);
    free(om);
    return best;
}
