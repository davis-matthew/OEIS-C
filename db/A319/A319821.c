/*
 * A319821  a(n) = log_2(A094269(n)).
 * https://oeis.org/A319821
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = log_2(phi(A003401(n))); A003401(n) = 2^s * prod of
 *            distinct Fermat primes with index set mask, so a(n) = mask +
 *            max(s-1,0) (Fermat prime 2^(2^i)+1 contributes 2^i)
 * Range:     u8 n <= 7728, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t A319821_d[32];
static int A319821_L[32];
static int A319821_m[32];
static bool A319821_init = false;

static void A319821_setup(void) {
    const uint64_t fermat[5] = {3, 5, 17, 257, 65537};
    int i, j, mask;
    for (mask = 0; mask < 32; mask++) {
        uint64_t p = 1;
        int L = 0;
        for (i = 0; i < 5; i++)
            if (mask & (1 << i)) p *= fermat[i];
        A319821_d[mask] = p;
        A319821_m[mask] = mask;
        while ((p >> L) != 0) L++;
        A319821_L[mask] = L;
    }
    for (i = 1; i < 32; i++) {
        uint64_t d = A319821_d[i];
        int L = A319821_L[i];
        int m = A319821_m[i];
        uint64_t key = d << (32 - L);
        j = i - 1;
        while (j >= 0 && (A319821_d[j] << (32 - A319821_L[j])) > key) {
            A319821_d[j + 1] = A319821_d[j];
            A319821_L[j + 1] = A319821_L[j];
            A319821_m[j + 1] = A319821_m[j];
            j--;
        }
        A319821_d[j + 1] = d;
        A319821_L[j + 1] = L;
        A319821_m[j + 1] = m;
    }
    A319821_init = true;
}

seq_t a(idx_t n) {
    idx_t remaining, k;
    int i;
    if (!A319821_init) A319821_setup();
    remaining = n;
    for (k = 0;; k++) {
        idx_t cnt = 0;
        for (i = 0; i < 32; i++)
            if ((idx_t)A319821_L[i] <= k + 1) cnt++;
        if (remaining > cnt) {
            remaining -= cnt;
            continue;
        }
        for (i = 0; i < 32; i++) {
            if ((idx_t)A319821_L[i] <= k + 1) {
                remaining--;
                if (remaining == 0) {
                    idx_t sh = k + 1 - (idx_t)A319821_L[i];
                    seq_t r = (seq_t)A319821_m[i];
                    if (sh > 0) r += (seq_t)(sh - 1);
                    return r;
                }
            }
        }
    }
}
