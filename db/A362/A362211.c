/*
 * A362211  a(n) is the unique solution to A323410(x) = A362185(n).
 * https://oeis.org/A362211
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = the unique x with A323410(x) = A362185(n); computed by a
 *            sieve over k = Q*(m - phi*(m)) + phi*(m), x = Q*m, doubling the
 *            limit K until n terms are found
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 2335, u64 n <= 2335,
 *            u128 n <= 2335, big any n
 * Validated: full, pass, 2335 terms through n = 2335 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

static uint64_t *A362211_xs = NULL;
static size_t A362211_nterms = 0;

static void A362211_build(uint64_t K)
{
    uint32_t *spf = (uint32_t *)malloc((K + 1) * sizeof(uint32_t));
    uint8_t *cnt = (uint8_t *)calloc(K + 1, 1);
    uint64_t *xv = (uint64_t *)calloc(K + 1, sizeof(uint64_t));
    uint32_t *pp = (uint32_t *)malloc((K + 1) * sizeof(uint32_t));
    uint32_t *pb = (uint32_t *)malloc((K + 1) * sizeof(uint32_t));
    size_t npp = 0;
    uint64_t i, j;

    for (i = 0; i <= K; i++) spf[i] = 0;
    for (i = 2; i <= K; i++) {
        if (spf[i] == 0) {
            for (j = i; j <= K; j += i)
                if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
    }
    for (i = 2; i <= K; i++) {
        uint64_t p = spf[i], t = i;
        while (t % p == 0) t /= p;
        if (t == 1) {
            pp[npp] = (uint32_t)i;
            pb[npp] = (uint32_t)p;
            npp++;
        }
    }
    cnt[0] = 1;
    xv[0] = 1;

    for (uint64_t m = 2; m <= K; m++) {
        uint64_t t = m, ph = 1, maxpp = 0;
        while (t > 1) {
            uint64_t p = spf[t], pe = 1;
            while (t % p == 0) { t /= p; pe *= p; }
            ph *= (pe - 1);
            if (pe > maxpp) maxpp = pe;
        }
        uint64_t am = m - ph;
        size_t lo = 0, hi = npp;
        while (lo < hi) {
            size_t mid = (lo + hi) / 2;
            if (pp[mid] > maxpp) hi = mid; else lo = mid + 1;
        }
        for (size_t q = lo; q < npp; q++) {
            uint64_t k = (uint64_t)pp[q] * am + ph;
            if (k > K) break;
            if (m % pb[q] == 0) continue;
            if (cnt[k] < 2) {
                cnt[k]++;
                xv[k] = (uint64_t)pp[q] * m;
            }
        }
    }

    free(A362211_xs);
    A362211_xs = (uint64_t *)malloc((K + 1) * sizeof(uint64_t));
    A362211_nterms = 0;
    for (i = 0; i <= K; i++) {
        if (i == 1) continue;
        if (cnt[i] == 1) A362211_xs[A362211_nterms++] = xv[i];
    }
    free(spf); free(cnt); free(xv); free(pp); free(pb);
}

seq_t a(idx_t n)
{
    static uint64_t K = 0;
    if (n == 0) return 0;
    while (A362211_nterms < (size_t)n) {
        K = (K == 0) ? 4096 : K * 2;
        A362211_build(K);
    }
    return (seq_t)A362211_xs[n - 1];
}
