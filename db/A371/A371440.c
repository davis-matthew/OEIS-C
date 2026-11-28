/*
 * A371440  Count of iteration steps for the iterates in A267371 that end in
 *          1.
 * https://oeis.org/A371440
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   simulation of A267371's construction. Start from "01" and at
 *            each step append the shortest prefix that occurs only once. Its
 *            length is l = 1 + (longest prefix occurrence at a position >=
 *            1). That length is updated from the prefix function and Z-values
 *            of the stored prefix of the limit string, so...
 * Range:     u8 n <= 77, u16 n <= 4000, u32 n <= 4000, u64 n <= 4000,
 *            u128 n <= 4000, big any n
 * Validated: full, pass, 4001 terms through n = 4000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>

static uint8_t  *A371440_T = NULL;   /* stored prefix of the limit string */
static uint32_t *A371440_PI = NULL;  /* prefix function of stored prefix  */
static size_t A371440_stored = 0, A371440_tcap = 0;

static uint64_t *A371440_segS = NULL, *A371440_segL = NULL;
static size_t A371440_nseg = 0, A371440_segcap = 0, A371440_cur = 0;

static uint64_t A371440_textlen = 0, A371440_s = 0, A371440_maxp = 0;
static uint64_t A371440_steps = 0;
static uint64_t *A371440_res = NULL;
static size_t A371440_rn = 0, A371440_rcap = 0;

static void A371440_treserve(size_t need)
{
    if (need <= A371440_tcap) return;
    size_t nc = A371440_tcap ? A371440_tcap : 1024;
    while (nc < need) nc <<= 1;
    uint8_t *t = (uint8_t *)realloc(A371440_T, nc);
    if (!t) abort();
    A371440_T = t;
    uint32_t *p = (uint32_t *)realloc(A371440_PI, nc * sizeof(uint32_t));
    if (!p) abort();
    A371440_PI = p;
    A371440_tcap = nc;
}

/* make sure T[0..m) and PI[0..m) are available (m <= textlen) */
static void A371440_ensure(uint64_t m)
{
    if (m <= A371440_stored) return;
    A371440_treserve((size_t)m);
    while (A371440_stored < m) {
        size_t pos = A371440_stored;
        while (A371440_segS[A371440_cur] + A371440_segL[A371440_cur] <= pos)
            A371440_cur++;
        uint8_t c = A371440_T[pos - (size_t)A371440_segS[A371440_cur]];
        A371440_T[pos] = c;
        uint32_t k = A371440_PI[pos - 1];
        while (k > 0 && A371440_T[k] != c) k = A371440_PI[k - 1];
        if (A371440_T[k] == c) k++;
        A371440_PI[pos] = k;
        A371440_stored = pos + 1;
    }
}

static void A371440_addseg(uint64_t st, uint64_t l)
{
    if (A371440_nseg >= A371440_segcap) {
        size_t nc = A371440_segcap ? A371440_segcap << 1 : 256;
        uint64_t *a1 = (uint64_t *)realloc(A371440_segS, nc * sizeof(uint64_t));
        if (!a1) abort();
        A371440_segS = a1;
        uint64_t *a2 = (uint64_t *)realloc(A371440_segL, nc * sizeof(uint64_t));
        if (!a2) abort();
        A371440_segL = a2;
        A371440_segcap = nc;
    }
    A371440_segS[A371440_nseg] = st;
    A371440_segL[A371440_nseg] = l;
    A371440_nseg++;
}

static void A371440_push(uint64_t v)
{
    if (A371440_rn >= A371440_rcap) {
        size_t nc = A371440_rcap ? A371440_rcap << 1 : 256;
        uint64_t *r = (uint64_t *)realloc(A371440_res, nc * sizeof(uint64_t));
        if (!r) abort();
        A371440_res = r;
        A371440_rcap = nc;
    }
    A371440_res[A371440_rn++] = v;
}

static void A371440_step(void)
{
    uint64_t l = A371440_maxp + 1;
    A371440_addseg(A371440_textlen, l);
    A371440_textlen += l;
    A371440_ensure(l);
    uint64_t news = l;
    uint64_t newmax = A371440_maxp > l ? A371440_maxp : l;
    uint64_t b = A371440_s;
    while (b > 0) {
        A371440_ensure(b + l);
        const uint8_t *T = A371440_T;
        uint64_t z = 0;
        while (z < l && T[b + z] == T[z]) z++;
        if (b + z > newmax) newmax = b + z;
        if (z == l && b + l > news) news = b + l;
        b = A371440_PI[b - 1];
    }
    A371440_s = news;
    A371440_maxp = newmax;
    A371440_steps++;
    if (A371440_T[l - 1] == 1)
        A371440_push(A371440_steps);
}

seq_t a(idx_t n)
{
    if (A371440_stored == 0) {
        A371440_treserve(1024);
        A371440_T[0] = 0;
        A371440_T[1] = 1;
        A371440_PI[0] = 0;
        A371440_PI[1] = 0;
        A371440_stored = 2;
        A371440_textlen = 2;
        A371440_s = 0;
        A371440_maxp = 0;
        A371440_push(0);
    }
    while ((uint64_t)A371440_rn <= (uint64_t)n)
        A371440_step();
    return (seq_t)A371440_res[(size_t)n];
}
