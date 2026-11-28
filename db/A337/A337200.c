/*
 * A337200  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A278222(A337194(i)) = A278222(A337194(j)), for all i, j >= 1.
 * https://oeis.org/A337200
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of f(n) =
 *            A278222(A337194(n)); A337194(n) = 1 + odd part of sigma(n).
 *            Computed by comparing prime signatures of f(k) for k = 1..n and
 *            labelling them by order of first appearance
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define A337200_W 65

static unsigned int *A337200_lab = 0;
static size_t A337200_nlab = 0, A337200_cap = 0;
static unsigned char *A337200_sigs = 0; /* class signatures, A337200_W bytes each */
static size_t A337200_ncls = 0, A337200_clscap = 0;

static uint64_t A337200_sigma(uint64_t n)
{
    uint64_t sum = 0;
    for (uint64_t d = 1; d * d <= n; ++d) {
        if (n % d == 0) {
            sum += d;
            uint64_t d2 = n / d;
            if (d2 != d) sum += d2;
        }
    }
    return sum;
}

/* signature (sorted descending exponents) of A005940(1+m) */
static void A337200_signature(uint64_t m, unsigned char *out)
{
    int e[72];
    int v[72];
    int i, j, cnt = 0, idx = 0;
    for (i = 0; i < 72; i++) e[i] = 0;
    while (m > 0) {
        if (m & 1) {
            e[idx]++;
            m = (m - 1) / 2;
        } else {
            m /= 2;
            idx++;
        }
    }
    for (i = 0; i < 72; i++) if (e[i] > 0) v[cnt++] = e[i];
    for (i = 1; i < cnt; i++) {
        int x = v[i];
        j = i - 1;
        while (j >= 0 && v[j] < x) { v[j + 1] = v[j]; j--; }
        v[j + 1] = x;
    }
    memset(out, 0, A337200_W);
    for (i = 0; i < cnt && i < A337200_W; i++) out[i] = (unsigned char)v[i];
}

seq_t a(idx_t n)
{
    size_t target = (size_t)n;
    if (target > A337200_nlab) {
        if (target + 1 > A337200_cap) {
            size_t nc = (target + 1) * 2;
            A337200_lab = (unsigned int *)realloc(A337200_lab, nc * sizeof(unsigned int));
            A337200_cap = nc;
        }
        while (A337200_nlab < target) {
            size_t k = A337200_nlab + 1;
            uint64_t s = A337200_sigma((uint64_t)k);
            while ((s & 1) == 0) s >>= 1;
            uint64_t m = s + 1;
            unsigned char sig[A337200_W];
            A337200_signature(m, sig);
            size_t c;
            for (c = 0; c < A337200_ncls; c++)
                if (memcmp(A337200_sigs + c * A337200_W, sig, A337200_W) == 0) break;
            if (c == A337200_ncls) {
                if (A337200_ncls + 1 > A337200_clscap) {
                    size_t nc = (A337200_clscap + 16) * 2;
                    A337200_sigs = (unsigned char *)realloc(A337200_sigs, nc * A337200_W);
                    A337200_clscap = nc;
                }
                memcpy(A337200_sigs + c * A337200_W, sig, A337200_W);
                A337200_ncls++;
            }
            A337200_lab[k] = (unsigned int)(c + 1);
            A337200_nlab = k;
        }
    }
    return (seq_t)A337200_lab[target];
}
