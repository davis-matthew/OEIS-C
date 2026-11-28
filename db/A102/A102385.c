/*
 * A102385  Primes in A004094.
 * https://oeis.org/A102385
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   search: for k = 0,1,2,..., test R(2^k) = A004094(k) (2^k with
 *            its decimal digits reversed) for primality; terms are listed in
 *            increasing order, so the primes found among powers with the same
 *            number of digits are sorted before they are appended
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 7, u64 n <= 10, u128 n <= 13,
 *            big any n
 * Validated: full, pass, 22 terms through n = 22 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static int A102385_fixed = -1;
static seq_t A102385_max;
static unsigned A102385_maxdig = 0;

static void A102385_init_mode(void)
{
    seq_t t = 1;
    int i;
    if (A102385_fixed >= 0)
        return;
    for (i = 0; i < 300; i++)
        t += t;
    A102385_fixed = (t == 0) ? 1 : 0;
    if (A102385_fixed) {
        seq_t m;
        A102385_max = (seq_t)0 - 1;
        m = A102385_max;
        A102385_maxdig = 0;
        while (m > 0) {
            A102385_maxdig++;
            m /= 10;
        }
    }
}

static seq_t A102385_mulmod(seq_t x, seq_t y, seq_t m)
{
    seq_t r;
    if (!A102385_fixed)
        return (x * y) % m;
    r = 0;
    x %= m;
    while (y > 0) {
        if ((y & 1) != 0)
            r = (r >= m - x) ? r - (m - x) : r + x;
        x = (x >= m - x) ? x - (m - x) : x + x;
        y >>= 1;
    }
    return r;
}

static seq_t A102385_powmod(seq_t b, seq_t e, seq_t m)
{
    seq_t r = 1;
    b %= m;
    while (e > 0) {
        if (e % 2 == 1)
            r = A102385_mulmod(r, b, m);
        e /= 2;
        if (e > 0)
            b = A102385_mulmod(b, b, m);
    }
    return r;
}

static bool A102385_isprime(seq_t m)
{
    static const unsigned bases[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    seq_t d, mm1;
    unsigned s = 0, i, r;
    if (m < 2)
        return false;
    for (i = 0; i < 12; i++) {
        if (m == bases[i])
            return true;
        if (m % bases[i] == 0)
            return false;
    }
    if (m < 1369)
        return true;
    mm1 = m - 1;
    d = mm1;
    while (d % 2 == 0) {
        d /= 2;
        s++;
    }
    for (i = 0; i < 12; i++) {
        seq_t x = A102385_powmod((seq_t)bases[i], d, m);
        bool comp = true;
        if (x == 1 || x == mm1)
            continue;
        for (r = 1; r < s; r++) {
            x = A102385_mulmod(x, x, m);
            if (x == mm1) {
                comp = false;
                break;
            }
        }
        if (comp)
            return false;
    }
    return true;
}

/* trial-division groups: products of small primes below 2^32 */
#define A102385_PLIM 3000
static uint32_t A102385_pr[512];
static uint64_t A102385_gprod[512];
static unsigned A102385_gstart[513];
static unsigned A102385_ngroups = 0;

static void A102385_init_groups(void)
{
    static unsigned char comp[A102385_PLIM + 1];
    unsigned i, j, np = 0;
    uint64_t prod = 1;
    if (A102385_ngroups)
        return;
    for (i = 2; i <= A102385_PLIM; i++) {
        if (comp[i])
            continue;
        for (j = i * i; j <= A102385_PLIM; j += i)
            comp[j] = 1;
        A102385_pr[np++] = i;
    }
    A102385_gstart[0] = 0;
    for (i = 0; i < np; i++) {
        if (prod * A102385_pr[i] >= ((uint64_t)1 << 32)) {
            A102385_gprod[A102385_ngroups] = prod;
            A102385_ngroups++;
            A102385_gstart[A102385_ngroups] = i;
            prod = 1;
        }
        prod *= A102385_pr[i];
    }
    A102385_gprod[A102385_ngroups] = prod;
    A102385_ngroups++;
    A102385_gstart[A102385_ngroups] = np;
}

/* search state */
static unsigned char *A102385_dg = NULL; /* digits of 2^k, least significant first */
static size_t A102385_dlen = 0, A102385_dcap = 0;
static uint32_t *A102385_chunk = NULL;
static size_t A102385_ccap = 0;
static seq_t *A102385_res = NULL;
static size_t A102385_rcount = 0, A102385_rcap = 0;
static seq_t *A102385_grp = NULL;
static size_t A102385_gcount = 0, A102385_gcap = 0;
static size_t A102385_glen = 0;
static bool A102385_done = false;

static void A102385_push(seq_t **arr, size_t *cnt, size_t *cap, seq_t v)
{
    if (*cnt >= *cap) {
        size_t nc = *cap ? *cap * 2 : 16, i;
        seq_t *na = mem_new(seq_t, nc);
        for (i = 0; i < *cnt; i++)
            na[i] = (*arr)[i];
        if (*arr)
            mem_free(*arr);
        *arr = na;
        *cap = nc;
    }
    (*arr)[*cnt] = v;
    (*cnt)++;
}

static void A102385_flush(void)
{
    size_t i, j;
    for (i = 1; i < A102385_gcount; i++) {
        seq_t key = A102385_grp[i];
        j = i;
        while (j > 0 && A102385_grp[j - 1] > key) {
            A102385_grp[j] = A102385_grp[j - 1];
            j--;
        }
        A102385_grp[j] = key;
    }
    for (i = 0; i < A102385_gcount; i++)
        A102385_push(&A102385_res, &A102385_rcount, &A102385_rcap, A102385_grp[i]);
    A102385_gcount = 0;
}

static void A102385_test_current(void)
{
    size_t len = A102385_dlen, head = len % 9, nch = 0, pos = 0, i;
    unsigned g;
    seq_t v;
    if (A102385_fixed) {
        bool over = false;
        if (len > A102385_maxdig)
            return;
        v = 0;
        for (i = 0; i < len; i++) {
            unsigned dd = A102385_dg[i];
            if (v > (A102385_max - (seq_t)dd) / 10) {
                over = true;
                break;
            }
            v = v * 10 + (seq_t)dd;
        }
        if (over)
            return;
        if (A102385_isprime(v))
            A102385_push(&A102385_grp, &A102385_gcount, &A102385_gcap, v);
        return;
    }
    /* build chunks of the reversed number (most significant = dg[0]) */
    if (len / 9 + 2 > A102385_ccap) {
        A102385_ccap = (len / 9 + 2) * 2;
        A102385_chunk = (uint32_t *)realloc(A102385_chunk, A102385_ccap * sizeof(uint32_t));
    }
    if (head) {
        uint32_t c = 0;
        for (i = 0; i < head; i++)
            c = c * 10 + A102385_dg[pos++];
        A102385_chunk[nch++] = c;
    }
    while (pos < len) {
        uint32_t c = 0;
        for (i = 0; i < 9; i++)
            c = c * 10 + A102385_dg[pos++];
        A102385_chunk[nch++] = c;
    }
    if (len >= 5) {
        for (g = 0; g < A102385_ngroups; g++) {
            uint64_t P = A102385_gprod[g], r = 0;
            unsigned q;
            size_t c0 = 0;
            if (head) {
                r = A102385_chunk[0] % P;
                c0 = 1;
            }
            for (i = c0; i < nch; i++)
                r = (r * 1000000000ULL + A102385_chunk[i]) % P;
            for (q = A102385_gstart[g]; q < A102385_gstart[g + 1]; q++)
                if (r % A102385_pr[q] == 0)
                    return;
        }
    }
    v = 0;
    {
        size_t c0 = 0;
        if (head) {
            v = (seq_t)A102385_chunk[0];
            c0 = 1;
        }
        for (i = c0; i < nch; i++)
            v = v * 1000000000 + (seq_t)A102385_chunk[i];
    }
    if (A102385_isprime(v))
        A102385_push(&A102385_grp, &A102385_gcount, &A102385_gcap, v);
}

static void A102385_double(void)
{
    unsigned carry = 0;
    size_t i;
    for (i = 0; i < A102385_dlen; i++) {
        unsigned t = (unsigned)A102385_dg[i] * 2 + carry;
        A102385_dg[i] = (unsigned char)(t % 10);
        carry = t / 10;
    }
    if (carry) {
        if (A102385_dlen >= A102385_dcap) {
            A102385_dcap *= 2;
            A102385_dg = (unsigned char *)realloc(A102385_dg, A102385_dcap);
        }
        A102385_dg[A102385_dlen++] = (unsigned char)carry;
    }
}

static void A102385_ensure(idx_t n)
{
    A102385_init_mode();
    A102385_init_groups();
    if (!A102385_dg) {
        A102385_dcap = 64;
        A102385_dg = (unsigned char *)malloc(A102385_dcap);
        A102385_dg[0] = 1;
        A102385_dlen = 1;
        A102385_glen = 0;
    }
    while (!A102385_done && (idx_t)A102385_rcount < n) {
        for (;;) {
            if (A102385_dlen != A102385_glen) {
                A102385_flush();
                A102385_glen = A102385_dlen;
                if (A102385_fixed && A102385_dlen > A102385_maxdig) {
                    A102385_done = true;
                    return;
                }
                if ((idx_t)A102385_rcount >= n)
                    return;
            }
            A102385_test_current();
            A102385_double();
        }
    }
}

seq_t a(idx_t n)
{
    if (n < 1)
        return (seq_t)0;
    A102385_ensure(n);
    if ((idx_t)A102385_rcount < n)
        return (seq_t)0;
    return A102385_res[n - 1];
}
