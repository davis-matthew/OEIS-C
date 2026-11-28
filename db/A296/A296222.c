/*
 * A296222  Decimal expansion of the limiting ratio of terms in A296221.
 * https://oeis.org/A296222
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, cons
 * Formula:   a(n) = n-th decimal digit of lim A296221(k)/A296221(k-1), where
 *            A296221(0)=1, A296221(1)=3, b(0)=2, A296221(k)=1+Sum_{i<k}
 *            A296221(i)*b(k-1-i), b = increasing complement of A296221.
 *            Computed with internal bignums (ratio of two far terms, long
 *            division for the digits)
 * Range:     u8 n <= 86, u16 n <= 86, u32 n <= 86, u64 n <= 86, u128 n <= 86,
 *            big any n
 * Validated: partial, pass, 86 terms through n = 86 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static unsigned char *g_dg = NULL;
static idx_t g_dn = 0;

static void A296222_compute(size_t D)
{
    size_t N = 4 * D + 40;
    size_t L = (N * 2) / 32 + 4;
    uint32_t *A = (uint32_t *)calloc((N + 1) * L, sizeof(uint32_t));
    uint64_t *b = (uint64_t *)calloc(N + 1, sizeof(uint64_t));
    uint64_t *sm = (uint64_t *)calloc(N + 2, sizeof(uint64_t));
    size_t smc = 0, n, i, j;
    A[0] = 1;
    b[0] = 2;
    sm[smc++] = 1;
    for (n = 1; n <= N; n++) {
        uint32_t *acc = A + n * L;
        uint64_t carry;
        for (i = 0; i < n; i++) {
            uint64_t m = b[n - 1 - i];
            const uint32_t *ai = A + i * L;
            carry = 0;
            for (j = 0; j < L; j++) {
                uint64_t t = (uint64_t)ai[j] * m + acc[j] + carry;
                acc[j] = (uint32_t)t;
                carry = t >> 32;
            }
        }
        carry = 1;
        for (j = 0; j < L && carry; j++) {
            uint64_t t = (uint64_t)acc[j] + carry;
            acc[j] = (uint32_t)t;
            carry = t >> 32;
        }
        {
            int small = 1;
            for (j = 2; j < L; j++) if (acc[j]) { small = 0; break; }
            if (small) sm[smc++] = (uint64_t)acc[0] | ((uint64_t)acc[1] << 32);
        }
        {
            uint64_t cur = b[n - 1] + 1;
            int again = 1;
            while (again) {
                again = 0;
                for (i = 0; i < smc; i++)
                    if (sm[i] == cur) { cur++; again = 1; break; }
            }
            b[n] = cur;
        }
    }
    {
        size_t W = L + 1;
        uint32_t *rem = (uint32_t *)calloc(W, sizeof(uint32_t));
        uint32_t *d = (uint32_t *)calloc(W, sizeof(uint32_t));
        unsigned char *dg = (unsigned char *)malloc(D + 1);
        size_t k;
        memcpy(rem, A + N * L, L * sizeof(uint32_t));
        memcpy(d, A + (N - 1) * L, L * sizeof(uint32_t));
        for (k = 0; k < D; k++) {
            int q = 0;
            if (k > 0) {
                uint64_t c = 0;
                for (j = 0; j < W; j++) {
                    uint64_t t = (uint64_t)rem[j] * 10 + c;
                    rem[j] = (uint32_t)t;
                    c = t >> 32;
                }
            }
            for (;;) {
                int ge = 1;
                for (j = W; j-- > 0;) {
                    if (rem[j] != d[j]) { ge = rem[j] > d[j]; break; }
                }
                if (!ge) break;
                {
                    int64_t br = 0;
                    for (j = 0; j < W; j++) {
                        int64_t t = (int64_t)rem[j] - (int64_t)d[j] - br;
                        if (t < 0) { t += ((int64_t)1 << 32); br = 1; } else br = 0;
                        rem[j] = (uint32_t)t;
                    }
                }
                q++;
            }
            dg[k] = (unsigned char)q;
        }
        free(g_dg);
        g_dg = dg;
        g_dn = (idx_t)D;
        free(rem);
        free(d);
    }
    free(A);
    free(b);
    free(sm);
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if (n > g_dn) {
        size_t D = (size_t)n * 2;
        if (D < 100) D = 100;
        A296222_compute(D);
    }
    return (seq_t)g_dg[n - 1];
}
