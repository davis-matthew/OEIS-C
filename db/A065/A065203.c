/*
 * A065203  Total number of primes (without multiplicity) dividing A064413(n).
 * https://oeis.org/A065203
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = omega(A064413(n)); computed by generating the EKG
 *            sequence with a sieve
 * Range:     u8 n <= 106, u16 n <= 106, u32 n <= 106, u64 n <= 106,
 *            u128 n <= 106, big any n
 * Validated: partial, pass, 106 terms through n = 106 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>

static unsigned char *A065203_om = NULL;
static uint64_t A065203_cnt = 0;

static void A065203_build(uint64_t N)
{
    uint64_t L = 4 * N + 100;
    uint32_t *spf = (uint32_t *)calloc(L + 1, sizeof(uint32_t));
    uint32_t *ptr = (uint32_t *)calloc(L + 1, sizeof(uint32_t));
    unsigned char *used = (unsigned char *)calloc(L + 1, 1);
    unsigned char *om = (unsigned char *)calloc(N + 2, 1);
    if (!spf || !ptr || !used || !om) exit(1);
    for (uint64_t i = 2; i <= L; i++) {
        if (spf[i] == 0) {
            for (uint64_t j = i; j <= L; j += i)
                if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
    }
    om[1] = 0;
    om[2] = 1;
    used[1] = 1;
    used[2] = 1;
    uint32_t prev = 2;
    for (uint64_t i = 3; i <= N; i++) {
        uint32_t x = prev;
        uint64_t best = (uint64_t)L + 1;
        while (x > 1) {
            uint32_t p = spf[x];
            while (x % p == 0) x /= p;
            uint64_t c = ptr[p] ? ptr[p] : p;
            while (c <= L && used[c]) c += p;
            ptr[p] = (c <= L) ? (uint32_t)c : 0;
            if (c <= L && c < best) best = c;
        }
        if (best > L) exit(1);
        used[best] = 1;
        prev = (uint32_t)best;
        unsigned char k = 0;
        uint32_t y = prev;
        while (y > 1) {
            uint32_t p = spf[y];
            k++;
            while (y % p == 0) y /= p;
        }
        om[i] = k;
    }
    free(spf);
    free(ptr);
    free(used);
    if (A065203_om) free(A065203_om);
    A065203_om = om;
    A065203_cnt = N;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (n > A065203_cnt) {
        uint64_t N = A065203_cnt * 2;
        if (N < (uint64_t)n) N = (uint64_t)n;
        if (N < 1024) N = 1024;
        A065203_build(N);
    }
    return (seq_t)A065203_om[n];
}
