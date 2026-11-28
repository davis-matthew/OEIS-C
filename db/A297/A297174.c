/*
 * A297174  An auxiliary sequence for computing A300250. See comments and
 *          examples.
 * https://oeis.org/A297174
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = sum_{k=1..tau(n)-1} 2^(p_k), where d_1<d_2<... are the
 *            divisors of n greater than 1, p_1 = A101296(d_1)-2, p_k =
 *            p_{k-1} + A101296(d_k) - 1 (computed directly)
 * Range:     u8 n <= 11, u16 n <= 23, u32 n <= 47, u64 n <= 119,
 *            u128 n <= 239, big any n
 * Validated: full, pass, 4096 terms through n = 4096 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static const uint64_t A297174_pr[16] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53};

/* count numbers of the form A025487 that are <= limit, built from cur */
static uint64_t A297174_cnt(uint64_t limit, int idx, int maxe, uint64_t cur) {
    uint64_t c = 1;
    if (idx >= 16) return c;
    uint64_t p = A297174_pr[idx];
    for (int e = 1; e <= maxe; e++) {
        if (cur > limit / p) break;
        cur *= p;
        c += A297174_cnt(limit, idx + 1, e, cur);
    }
    return c;
}

static int A297174_cmp(const void *x, const void *y) {
    uint64_t a = *(const uint64_t *)x, b = *(const uint64_t *)y;
    return a < b ? -1 : (a > b ? 1 : 0);
}

/* rank of prime signature of d (A101296) */
static uint64_t A297174_rank(uint64_t d, const uint64_t *ps, int np) {
    int ex[64];
    int k = 0;
    for (int i = 0; i < np; i++) {
        int e = 0;
        while (d % ps[i] == 0) { d /= ps[i]; e++; }
        if (e) ex[k++] = e;
    }
    for (int i = 1; i < k; i++) {
        int key = ex[i], j = i;
        while (j > 0 && ex[j-1] < key) { ex[j] = ex[j-1]; j--; }
        ex[j] = key;
    }
    uint64_t least = 1;
    for (int i = 0; i < k; i++)
        for (int e = 0; e < ex[i]; e++) least *= A297174_pr[i];
    return A297174_cnt(least, 0, 64, 1);
}

seq_t a(idx_t n) {
    seq_t res = 0;
    if (n <= 1) return res;
    uint64_t ps[32]; int es[32]; int np = 0;
    uint64_t x = n;
    for (uint64_t p = 2; p * p <= x; p += (p == 2 ? 1 : 2)) {
        if (x % p == 0) {
            int e = 0;
            while (x % p == 0) { x /= p; e++; }
            ps[np] = p; es[np] = e; np++;
        }
    }
    if (x > 1) { ps[np] = x; es[np] = 1; np++; }
    size_t nd = 1;
    for (int i = 0; i < np; i++) nd *= (size_t)(es[i] + 1);
    uint64_t *ds = (uint64_t *)malloc(nd * sizeof(uint64_t));
    if (!ds) abort();
    size_t cntd = 1;
    ds[0] = 1;
    for (int i = 0; i < np; i++) {
        size_t cur = cntd;
        uint64_t pw = 1;
        for (int e = 1; e <= es[i]; e++) {
            pw *= ps[i];
            for (size_t j = 0; j < cur; j++) ds[cntd++] = ds[j] * pw;
        }
    }
    qsort(ds, cntd, sizeof(uint64_t), A297174_cmp);
    long long pos = -1;
    for (size_t i = 1; i < cntd; i++) {
        uint64_t r = A297174_rank(ds[i], ps, np);
        pos += (long long)r - 1;
        res += ((seq_t)1) << pos;
    }
    free(ds);
    return res;
}
