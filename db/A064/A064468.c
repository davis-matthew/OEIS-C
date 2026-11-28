/*
 * A064468  Positions of powers of 2 in A064413 (if it starts at 2).
 * https://oeis.org/A064468
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k-1 where A064413(k) = 2^n (EKG sequence A064413 with its
 *            leading 1 dropped, so positions are shifted by 1); computed by
 *            simulating the EKG sequence with a sieve
 * Range:     u8 n <= 8, u16 n <= 16, u32 n <= 23, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 23 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

static int A064468_done = 0;
static uint64_t A064468_res[64];

static void A064468_run(int N)
{
    size_t L = ((size_t)1 << (N + 1)) + 1024;
    uint32_t *spf = (uint32_t *)calloc(L + 1, sizeof(uint32_t));
    uint32_t *ptr = (uint32_t *)calloc(L + 1, sizeof(uint32_t));
    unsigned char *used = (unsigned char *)calloc(L + 1, 1);
    if (!spf || !ptr || !used) exit(1);
    for (size_t i = 2; i <= L; i++) {
        if (spf[i] == 0) {
            for (size_t j = i; j <= L; j += i)
                if (spf[j] == 0) spf[j] = (uint32_t)i;
            ptr[i] = (uint32_t)i;
        }
    }
    used[1] = used[2] = 1;
    memset(A064468_res, 0, sizeof(A064468_res));
    A064468_res[1] = 1;               /* 2 at position 2 -> 2-1 */
    uint32_t prev = 2;
    uint64_t pos = 2;
    int found = 1;
    while (found < N) {
        uint32_t x = prev, best = 0xFFFFFFFFu;
        while (x > 1) {
            uint32_t p = spf[x];
            while (x % p == 0) x /= p;
            uint32_t c = ptr[p];
            while (c <= L && used[c]) c += p;
            ptr[p] = c;
            if (c < best) best = c;
        }
        if (best > L) exit(1);
        used[best] = 1;
        pos++;
        prev = best;
        if ((best & (best - 1)) == 0) {
            int k = 0;
            uint32_t t = best;
            while (t > 1) { t >>= 1; k++; }
            if (k >= 2 && k <= N) { A064468_res[k] = pos - 1; found = k; }
        }
    }
    free(spf);
    free(ptr);
    free(used);
    A064468_done = N;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if ((int)n > A064468_done) {
        int N = (int)n;
        if (N < 24) N = 24;
        A064468_run(N);
    }
    return (seq_t)A064468_res[n];
}
