/*
 * A351094  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A351092(i) = A351092(j), for all i, j >= 1.
 * https://oeis.org/A351094
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = restricted growth transform of A351092 (A351092(n)
 *            depends only on the odd part of n, and equal values are detected
 *            by comparing ternary-2-digit exponent vectors over the odd
 *            divisors; classes are numbered by first appearance)
 * Range:     u8 n <= 1420, u16 n <= 20000, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint32_t *A351094_cls = 0;   /* class id per odd j, index (j-1)/2 */
static uint64_t *A351094_hash = 0;  /* hash per class */
static uint64_t A351094_done = 0;   /* number of odd j processed */
static uint64_t A351094_ncls = 0;
static uint64_t A351094_cap = 0;

static void A351094_add(uint64_t d, unsigned char *cnt)
{
    int pos = 0;
    while (d > 0) {
        if (d % 3 == 2)
            cnt[pos]++;
        d /= 3;
        pos++;
    }
}

static uint64_t A351094_key(uint64_t m)
{
    unsigned char cnt[48];
    memset(cnt, 0, sizeof(cnt));
    for (uint64_t i = 1; i <= m / i; i++) {
        if (m % i == 0) {
            A351094_add(i, cnt);
            uint64_t q = m / i;
            if (q != i)
                A351094_add(q, cnt);
        }
    }
    uint64_t h = 1469598103934665603ULL;
    for (int k = 0; k < 48; k++) {
        h ^= cnt[k];
        h *= 1099511628211ULL;
    }
    return h;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    if (m == 0)
        return (seq_t)0;
    while ((m & 1) == 0)
        m >>= 1;
    uint64_t need = (m - 1) / 2 + 1;
    if (need > A351094_cap) {
        uint64_t nc = need * 2 + 16;
        A351094_cls = (uint32_t *)realloc(A351094_cls, nc * sizeof(uint32_t));
        A351094_hash = (uint64_t *)realloc(A351094_hash, nc * sizeof(uint64_t));
        A351094_cap = nc;
    }
    while (A351094_done < need) {
        uint64_t j = 2 * A351094_done + 1;
        uint64_t h = A351094_key(j);
        uint64_t found = A351094_ncls;
        for (uint64_t c = 0; c < A351094_ncls; c++) {
            if (A351094_hash[c] == h) {
                found = c;
                break;
            }
        }
        if (found == A351094_ncls) {
            A351094_hash[found] = h;
            A351094_ncls++;
        }
        A351094_cls[A351094_done] = (uint32_t)found;
        A351094_done++;
    }
    return (seq_t)(A351094_cls[need - 1] + 1);
}
