/*
 * A340272  First position of n in A308712, or -1 if that number is not in
 *          A308712.
 * https://oeis.org/A340272
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = first index k with A308712(k) = n; computed by generating
 *            A308712 (b(0)=0, b(1)=1; b(k)=b(k-1)/2 if integer and new, else
 *            3*b(k-1)+(b(k-1) mod 2)) in 64-bit integers with a hash of first
 *            positions, until n appears (no cap; every n <= 10000 appears by k = 868404)
 * Range:     u8 n <= 54, u16 n <= 2186, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t *A340272_key = NULL;     /* open addressing: value + 1 (0 = empty) */
static uint32_t *A340272_pos = NULL;
static uint64_t A340272_hcap = 0, A340272_hcnt = 0;
static uint64_t A340272_len = 0, A340272_last = 0;

static uint64_t A340272_h(uint64_t x) { x ^= x >> 33; x *= 0xff51afd7ed558ccdULL; x ^= x >> 33; return x; }

static int64_t A340272_find(uint64_t v)
{
    uint64_t m = A340272_hcap - 1, i = A340272_h(v) & m;
    while (A340272_key[i]) {
        if (A340272_key[i] == v + 1) return (int64_t)A340272_pos[i];
        i = (i + 1) & m;
    }
    return -1;
}

static void A340272_ins(uint64_t v, uint32_t k);

static void A340272_rehash(void)
{
    uint64_t oc = A340272_hcap, *ok = A340272_key;
    uint32_t *op = A340272_pos;
    A340272_hcap = oc ? 2 * oc : ((uint64_t)1 << 16);
    A340272_key = (uint64_t *)calloc((size_t)A340272_hcap, sizeof(uint64_t));
    A340272_pos = (uint32_t *)calloc((size_t)A340272_hcap, sizeof(uint32_t));
    if (!A340272_key || !A340272_pos) abort();
    A340272_hcnt = 0;
    for (uint64_t i = 0; i < oc; i++) if (ok[i]) A340272_ins(ok[i] - 1, op[i]);
    free(ok); free(op);
}

static void A340272_ins(uint64_t v, uint32_t k)
{
    if (2 * (A340272_hcnt + 1) > A340272_hcap) A340272_rehash();
    uint64_t m = A340272_hcap - 1, i = A340272_h(v) & m;
    while (A340272_key[i]) { if (A340272_key[i] == v + 1) return; i = (i + 1) & m; }
    A340272_key[i] = v + 1; A340272_pos[i] = k; A340272_hcnt++;
}

seq_t a(idx_t n)
{
    if (A340272_len == 0) {
        A340272_rehash();
        A340272_ins(0, 0); A340272_ins(1, 1);
        A340272_len = 2; A340272_last = 1;
    }
    int64_t f = A340272_find((uint64_t)n);
    while (f < 0) {
        uint64_t p = A340272_last, x;
        if (p % 2 == 0 && A340272_find(p / 2) < 0) x = p / 2;
        else x = 3 * p + (p & 1);
        if (A340272_find(x) < 0) A340272_ins(x, (uint32_t)A340272_len);
        A340272_last = x;
        A340272_len++;
        if (x == (uint64_t)n) f = A340272_find(x);
    }
    return (seq_t)f;
}
