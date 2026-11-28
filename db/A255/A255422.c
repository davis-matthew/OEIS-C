/*
 * A255422  Permutation of natural numbers: a(1) = 1 and for n > 1, if n is
 *          k-th ludic number larger than 1 [i.e., n = A003309(k+1)], a(n) =
 *          nthprime(a(k)), otherwise, when n is k-th nonludic number [i.e., n
 *          = A192607(k)], a(n) = nthcomposite(a(k)), where nthcomposite =
 *          A002808, nthprime = A000040.
 * https://oeis.org/A255422
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(1)=1; for n>1, if n is the (k+1)-th ludic number (A003309),
 *            a(n) = A000040(a(k)); otherwise n is the k-th nonludic number
 *            and a(n) = A002808(a(k)). Computed iteratively with a ludic
 *            sieve and prime/composite tables
 * Range:     u8 n <= 140, u16 n <= 8192, u32 n <= 8192, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8192 terms through n = 8192 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static void A255422_fw_dec(uint32_t *t, size_t m, size_t p)
{
    while (p <= m) {
        t[p]--;
        p += p & (~p + 1);
    }
}

static size_t A255422_fw_find(const uint32_t *t, size_t m, size_t top, uint64_t k)
{
    size_t pos = 0;
    size_t step;
    for (step = top; step > 0; step >>= 1) {
        size_t nx = pos + step;
        if (nx <= m && t[nx] < k) {
            pos = nx;
            k -= t[nx];
        }
    }
    return pos + 1;
}

/* ludic numbers up to L (including 1); returns count, array via out */
static size_t A255422_ludics(uint64_t L, uint64_t **outp)
{
    size_t m = (size_t)(L - 1);
    uint32_t *t = (uint32_t *)malloc((m + 1) * sizeof(uint32_t));
    uint64_t *out = (uint64_t *)malloc((m + 2) * sizeof(uint64_t));
    size_t i, top, cnt = 0;
    uint64_t rem = m;

    t[0] = 0;
    for (i = 1; i <= m; i++) t[i] = (uint32_t)(i & (~i + 1));
    top = 1;
    while (top * 2 <= m) top *= 2;

    out[cnt++] = 1;
    while (rem > 0) {
        size_t p = A255422_fw_find(t, m, top, 1);
        uint64_t k = (uint64_t)p + 1;
        uint64_t idx;
        out[cnt++] = k;
        A255422_fw_dec(t, m, p);
        rem--;
        idx = k;
        while (idx <= rem) {
            size_t q = A255422_fw_find(t, m, top, idx);
            A255422_fw_dec(t, m, q);
            rem--;
            idx += k - 1;
        }
    }
    free(t);
    *outp = out;
    return cnt;
}

static uint64_t *A255422_pl = NULL;
static uint64_t *A255422_cl = NULL;
static size_t A255422_pc = 0, A255422_cc = 0;
static uint64_t A255422_lim = 0;

static void A255422_ensure(uint64_t need)
{
    while (A255422_pc < need || A255422_cc < need) {
        uint64_t lim = A255422_lim < 1024 ? 1024 : A255422_lim * 2;
        unsigned char *comp = (unsigned char *)calloc((size_t)lim + 1, 1);
        uint64_t i, j;
        size_t pc = 0, cc = 0;
        uint64_t *pl, *cl;
        for (i = 2; i * i <= lim; i++)
            if (!comp[i])
                for (j = i * i; j <= lim; j += i) comp[j] = 1;
        for (i = 2; i <= lim; i++) {
            if (comp[i]) cc++; else pc++;
        }
        pl = (uint64_t *)malloc((pc + 1) * sizeof(uint64_t));
        cl = (uint64_t *)malloc((cc + 1) * sizeof(uint64_t));
        pc = 0; cc = 0;
        for (i = 2; i <= lim; i++) {
            if (comp[i]) cl[cc++] = i; else pl[pc++] = i;
        }
        free(comp);
        free(A255422_pl);
        free(A255422_cl);
        A255422_pl = pl;
        A255422_cl = cl;
        A255422_pc = pc;
        A255422_cc = cc;
        A255422_lim = lim;
    }
}

static seq_t *A255422_memo = NULL;
static idx_t A255422_have = 0;

static void A255422_build(idx_t N)
{
    uint64_t *lv;
    size_t lc, i;
    unsigned char *isl;
    seq_t *arr;
    idx_t m;
    uint64_t c = 1, nl = 0;

    lc = A255422_ludics((uint64_t)N * 2 + 100, &lv);
    isl = (unsigned char *)calloc((size_t)N + 2, 1);
    for (i = 0; i < lc; i++)
        if (lv[i] <= (uint64_t)N) isl[lv[i]] = 1;
    free(lv);

    arr = mem_new(seq_t, (size_t)N + 2);
    arr[1] = 1;
    for (m = 2; m <= N; m++) {
        seq_t prev;
        uint64_t k;
        if (isl[m]) { c++; k = c - 1; }
        else { nl++; k = nl; }
        prev = arr[k];
        if (prev == 0 || prev > (seq_t)50000000) {
            arr[m] = 0;
        } else {
            uint64_t v = (uint64_t)(long long)prev;
            A255422_ensure(v);
            arr[m] = (seq_t)(isl[m] ? A255422_pl[v - 1] : A255422_cl[v - 1]);
        }
    }
    free(isl);
    if (A255422_memo) mem_free(A255422_memo);
    A255422_memo = arr;
    A255422_have = N;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if (n > A255422_have) {
        idx_t N = n;
        if (N < A255422_have * 2) N = A255422_have * 2;
        if (N < 64) N = 64;
        A255422_build(N);
    }
    return A255422_memo[n];
}
