/*
 * A183056  Cyclops partition numbers.
 * https://oeis.org/A183056
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th term of the intersection of A000041 and A134808;
 *            computed by scanning partition numbers p(m) (Euler pentagonal
 *            recurrence, p(0)=1) and keeping those with an odd digit count, a
 *            single zero as the middle digit and no other zeros
 * Range:     u8 n <= 1, u16 n <= 2, u32 n <= 3, u64 n <= 7, u128 n <= 11,
 *            big any n
 * Validated: partial, pass, 11 terms through n = 11 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *cy_P = NULL;
static long double *cy_L = NULL;
static size_t cy_cap = 0;
static size_t cy_len = 0;
static seq_t *cy_found = NULL;
static size_t cy_fcap = 0;
static size_t cy_fcnt = 0;
static int cy_exhausted = 0;
static long double cy_limit = 0.0L;
static int cy_limit_set = 0;

static int cy_is_cyclops(seq_t x)
{
    unsigned char buf[6000];
    size_t len = 0, i;
    while (x > 0) {
        if (len >= 6000) return 0;
        buf[len++] = (unsigned char)(long long)(x % 10);
        x /= 10;
    }
    if (len < 3 || (len & 1) == 0) return 0;
    for (i = 0; i < len; i++) {
        if (i == len / 2) {
            if (buf[i] != 0) return 0;
        } else if (buf[i] == 0) {
            return 0;
        }
    }
    return 1;
}

static void cy_next_partition(void)
{
    size_t m = cy_len;
    if (m >= cy_cap) {
        size_t ncap = cy_cap ? cy_cap * 2 : 256;
        seq_t *np = mem_new(seq_t, ncap);
        long double *nl = (long double *)malloc(ncap * sizeof(long double));
        size_t i;
        for (i = 0; i < ncap; i++) nl[i] = 0.0L;
        for (i = 0; i < cy_len; i++) {
            np[i] = cy_P[i];
            nl[i] = cy_L[i];
        }
        if (cy_P) mem_free(cy_P);
        if (cy_L) free(cy_L);
        cy_P = np;
        cy_L = nl;
        cy_cap = ncap;
    }
    if (m == 0) {
        cy_P[0] = 1;
        cy_L[0] = 1.0L;
    } else {
        seq_t pos = 0, neg = 0;
        long double lp = 0.0L;
        size_t k;
        for (k = 1;; k++) {
            size_t g1 = k * (3 * k - 1) / 2;
            size_t g2 = k * (3 * k + 1) / 2;
            long double s;
            if (g1 > m) break;
            s = cy_L[m - g1];
            if (g2 <= m) s += cy_L[m - g2];
            if (k & 1) {
                pos += cy_P[m - g1];
                if (g2 <= m) pos += cy_P[m - g2];
                lp += s;
            } else {
                neg += cy_P[m - g1];
                if (g2 <= m) neg += cy_P[m - g2];
                lp -= s;
            }
        }
        cy_P[m] = pos - neg;
        cy_L[m] = lp;
    }
    cy_len++;
}

seq_t a(idx_t n)
{
    if (!cy_limit_set) {
        cy_limit_set = 1;
        if (sizeof(seq_t) <= 16) {
            size_t b = sizeof(seq_t) * 8, i;
            long double v = 1.0L;
            for (i = 0; i < b; i++) v *= 2.0L;
            cy_limit = v * 0.999L;
        } else {
            cy_limit = 0.0L;
        }
    }
    while ((idx_t)cy_fcnt < n && !cy_exhausted) {
        size_t m = cy_len;
        cy_next_partition();
        if (cy_limit > 0.0L && cy_L[m] >= cy_limit) {
            cy_exhausted = 1;
            break;
        }
        if (cy_is_cyclops(cy_P[m])) {
            if (cy_fcnt >= cy_fcap) {
                size_t ncap = cy_fcap ? cy_fcap * 2 : 32, i;
                seq_t *nf = mem_new(seq_t, ncap);
                for (i = 0; i < cy_fcnt; i++) nf[i] = cy_found[i];
                if (cy_found) mem_free(cy_found);
                cy_found = nf;
                cy_fcap = ncap;
            }
            cy_found[cy_fcnt++] = cy_P[m];
        }
    }
    if (n >= 1 && (idx_t)cy_fcnt >= n) return cy_found[n - 1];
    return 0;
}
