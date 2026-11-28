/*
 * A318832  Restricted growth sequence transform of A278222(A000203(n)).
 * https://oeis.org/A318832
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of the multiset of
 *            lengths of 1-runs in binary sigma(n) (A278222(A000203(n)) up to
 *            relabeling); labels assigned in order of first appearance for m
 *            = 1..n
 * Range:     u8 n <= 63420, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t rgs_sigma(uint64_t m)
{
    uint64_t result = 1, p;
    for (p = 2; p * p <= m; p += (p == 2 ? 1 : 2)) {
        if (m % p == 0) {
            uint64_t term = 1, pw = 1;
            while (m % p == 0) { m /= p; pw *= p; term += pw; }
            result *= term;
        }
    }
    if (m > 1) result *= (m + 1);
    return result;
}

static uint32_t *rgs_cls = 0;       /* class id per m (1-based index m-1) */
static uint64_t rgs_done = 0;
static uint64_t rgs_cap = 0;
static unsigned char *rgs_sigs = 0; /* 65 bytes per distinct class */
static uint64_t *rgs_hash = 0;
static uint32_t rgs_ncls = 0;
static uint32_t rgs_capcls = 0;

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if ((uint64_t)n > rgs_cap) {
        uint64_t nc = rgs_cap ? rgs_cap : 1024;
        while (nc < (uint64_t)n) nc *= 2;
        rgs_cls = (uint32_t *)realloc(rgs_cls, nc * sizeof(uint32_t));
        rgs_cap = nc;
    }
    while (rgs_done < (uint64_t)n) {
        uint64_t m = rgs_done + 1;
        uint64_t s = rgs_sigma(m);
        unsigned char cnt[65];
        memset(cnt, 0, sizeof(cnt));
        int run = 0;
        while (s) {
            if (s & 1) run++;
            else { if (run) cnt[run]++; run = 0; }
            s >>= 1;
        }
        if (run) cnt[run]++;
        uint64_t h = 1469598103934665603ULL;
        for (int i = 0; i < 65; i++) { h ^= cnt[i]; h *= 1099511628211ULL; }
        uint32_t found = 0;
        uint32_t k;
        for (k = 0; k < rgs_ncls; k++) {
            if (rgs_hash[k] == h && memcmp(rgs_sigs + (size_t)k * 65, cnt, 65) == 0) {
                found = k + 1;
                break;
            }
        }
        if (!found) {
            if (rgs_ncls == rgs_capcls) {
                rgs_capcls = rgs_capcls ? rgs_capcls * 2 : 256;
                rgs_sigs = (unsigned char *)realloc(rgs_sigs, (size_t)rgs_capcls * 65);
                rgs_hash = (uint64_t *)realloc(rgs_hash, (size_t)rgs_capcls * sizeof(uint64_t));
            }
            memcpy(rgs_sigs + (size_t)rgs_ncls * 65, cnt, 65);
            rgs_hash[rgs_ncls] = h;
            rgs_ncls++;
            found = rgs_ncls;
        }
        rgs_cls[rgs_done] = found;
        rgs_done++;
    }
    return (seq_t)rgs_cls[n - 1];
}
