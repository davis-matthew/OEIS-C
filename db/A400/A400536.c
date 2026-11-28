/*
 * A400536  a(n) = A238690(A071364(n)).
 * https://oeis.org/A400536
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A238690(A071364(n)); r = A071364(n) is built from the
 *            exponent signature of n, then A238690(r) counts m <= r whose
 *            descending prime list is componentwise <= that of r (sieve +
 *            direct comparison)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t A071364_r(uint64_t temp)
{
    static const uint64_t pr[20] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71};
    int exps[20];
    int cnt = 0;
    uint64_t p;
    uint64_t res = 1;
    int i;
    if (temp <= 1) return 1;
    for (p = 2; p * p <= temp; p += (p == 2 ? 1 : 2)) {
        if (temp % p == 0) {
            int e = 0;
            while (temp % p == 0) { temp /= p; e++; }
            exps[cnt++] = e;
        }
    }
    if (temp > 1) exps[cnt++] = 1;
    for (i = 0; i < cnt; i++) {
        int e;
        for (e = 0; e < exps[i]; e++) res *= pr[i];
    }
    return res;
}

static int desc_primes(const uint32_t *spf, uint64_t m, uint32_t *buf)
{
    int cnt = 0, j;
    uint32_t tmp[64];
    while (m > 1) {
        uint32_t p = spf[m];
        tmp[cnt++] = p;
        m /= p;
    }
    for (j = 0; j < cnt; j++) buf[j] = tmp[cnt - 1 - j];
    return cnt;
}

seq_t a(idx_t n)
{
    uint64_t r, i, j, m;
    uint32_t *spf;
    uint32_t br[64], bm[64];
    int lr, lm, k;
    uint64_t count = 0;

    if (n == 0) return 0;
    r = A071364_r((uint64_t)n);
    spf = (uint32_t *)calloc((size_t)r + 2, sizeof(uint32_t));
    for (i = 2; i <= r; i++) {
        if (!spf[i]) {
            spf[i] = (uint32_t)i;
            if (i * i <= r)
                for (j = i * i; j <= r; j += i)
                    if (!spf[j]) spf[j] = (uint32_t)i;
        }
    }
    spf[1] = 1;
    lr = desc_primes(spf, r, br);
    for (m = 1; m <= r; m++) {
        bool ok = true;
        lm = desc_primes(spf, m, bm);
        if (lm > lr) continue;
        for (k = 0; k < lm; k++) {
            if (bm[k] > br[k]) { ok = false; break; }
        }
        if (ok) count++;
    }
    free(spf);
    return (seq_t)count;
}
