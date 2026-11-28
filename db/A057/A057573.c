/*
 * A057573  Number of primes in A051351 which have index <= 10^n.
 * https://oeis.org/A057573
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = #{ i <= 10^n : A051351(i) is prime }, where A051351(i) =
 *            A051351(i-1) + digitsum(prime(i)), A051351(0) = 0. Computed with
 *            one segmented odd-only sieve: each segment yields the primes
 *            (whose digit sums are queued as deltas) and also tests the
 *            queued partial sums that land inside it
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 8, u64 n <= 8, u128 n <= 8,
 *            big any n
 * Validated: partial, pass, 9 terms through n = 8 (2026-11-21)
 * Helpers:   is_prime_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>
#include "../utils/mem.h"
#include "../utils/is_prime_u64.h"

static uint64_t A057573_res[20];
static int A057573_done = -1;

static void A057573_compute(int n)
{
    const uint64_t BL = 400000;
    const uint32_t S = (uint32_t)1 << 17;          /* odd slots per segment */
    const uint32_t M = 3u * 5 * 7 * 11 * 13 * 17;  /* presieve period (odd slots) */
    static const uint32_t smallp[6] = {3, 5, 7, 11, 13, 17};
    uint64_t target = 1;
    int k;
    for (k = 0; k < n; k++) target *= 10;

    /* digit sums of 0..9999 */
    unsigned char *T = (unsigned char *)malloc(10000);
    for (int i = 0; i < 10000; i++)
        T[i] = (unsigned char)(i % 10 + (i / 10) % 10 + (i / 100) % 10 + i / 1000);

    /* base primes > 17 */
    unsigned char *bs = (unsigned char *)calloc(BL + 1, 1);
    uint32_t *bp = (uint32_t *)malloc(sizeof(uint32_t) * 40000);
    size_t nb = 0;
    for (uint64_t i = 2; i <= BL; i++) {
        if (!bs[i]) {
            if (i > 17) bp[nb++] = (uint32_t)i;
            for (uint64_t j = i * i; j <= BL; j += i) bs[j] = 1;
        }
    }
    free(bs);
    uint32_t *off = (uint32_t *)malloc(sizeof(uint32_t) * (nb + 1));

    /* presieve pattern: pat[j] represents 2j+1 */
    unsigned char *pat = (unsigned char *)malloc(M);
    for (uint32_t j = 0; j < M; j++) {
        uint32_t v = 2 * j + 1;
        unsigned char ok = 1;
        for (int t = 0; t < 6; t++)
            if (v % smallp[t] == 0) { ok = 0; break; }
        pat[j] = ok;
    }

    unsigned char *seg = (unsigned char *)malloc(S);

    /* queue of digit-sum deltas */
    size_t qcap = (size_t)1 << 20, qh = 0, qt = 0;
    unsigned char *q = (unsigned char *)malloc(qcap);

    uint64_t idx = 1, ci = 0, cnt = 0, scur = 0, nextck = 1;
    int nk = 0;
    q[qt++] = 2; /* prime 2 */

    size_t na = 0;
    uint64_t lo = 1;
    while (ci < target) {
        uint64_t hi = lo + 2 * (uint64_t)S;

        /* presieve fill */
        uint32_t pos = 0, po = (uint32_t)(((lo - 1) / 2) % M);
        while (pos < S) {
            uint32_t len = M - po;
            if (len > S - pos) len = S - pos;
            memcpy(seg + pos, pat + po, len);
            pos += len;
            po = 0;
        }
        if (lo == 1) {
            seg[0] = 0;
            for (int t = 0; t < 6; t++) seg[(smallp[t] - 1) / 2] = 1;
        }

        while (na < nb && (uint64_t)bp[na] * bp[na] < hi) {
            uint64_t p = bp[na];
            off[na] = (uint32_t)((p * p - lo) / 2);
            na++;
        }
        for (size_t j = 0; j < na; j++) {
            uint32_t p = bp[j];
            uint32_t t = off[j];
            for (; t < S; t += p) seg[t] = 0;
            off[j] = t - S;
        }

        /* enumerate primes, push digit sums */
        if (idx < target) {
            for (uint32_t i = 0; i < S; i++) {
                if (!seg[i]) continue;
                uint64_t p = lo + 2 * (uint64_t)i;
                unsigned d = 0;
                while (p) { d += T[p % 10000]; p /= 10000; }
                if (qt == qcap) {
                    if (qh > 0 && qh >= qt / 2) {
                        memmove(q, q + qh, qt - qh);
                        qt -= qh;
                        qh = 0;
                    } else {
                        qcap *= 2;
                        q = (unsigned char *)realloc(q, qcap);
                    }
                }
                q[qt++] = (unsigned char)d;
                idx++;
                if (idx >= target) break;
            }
        }

        /* consume sums lying below hi */
        while (ci < target && qh < qt) {
            uint64_t s = scur + q[qh];
            if (s >= hi) break;
            qh++;
            scur = s;
            ci++;
            bool pr;
            if (s < lo) pr = is_prime_u64(s);
            else if (s == 2) pr = true;
            else if ((s & 1) == 0) pr = false;
            else pr = seg[(s - lo) / 2] != 0;
            if (pr) cnt++;
            if (ci == nextck) {
                A057573_res[nk++] = cnt;
                nextck *= 10;
            }
        }
        lo = hi;
    }

    free(q);
    free(seg);
    free(pat);
    free(off);
    free(bp);
    free(T);
    A057573_done = n;
}

seq_t a(idx_t n)
{
    if (n > 19) return (seq_t)0;
    if ((int)n > A057573_done) A057573_compute((int)n);
    return (seq_t)A057573_res[(int)n];
}
