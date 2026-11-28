/*
 * A132075  A conjectured permutation of the positive integers such that for
 *          every n, a(n) is the largest number among a(1), a(2), ..., a(n)
 *          that when added to a(n+1) gives a prime.
 * https://oeis.org/A132075
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   no closed form; a(1..3) = 1,2,3, then for r = 1,2,3,... take row
 *            r of A088643 reversed, keep its first floor(r/4) terms, and
 *            adopt that list whenever it extends the current list (the limit
 *            of reversed A088643 rows)
 * Range:     u8 n <= 94, u16 n <= 94, u32 n <= 94, u64 n <= 94, u128 n <= 94,
 *            big any n
 * Validated: partial, pass, 94 terms through n = 94 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>

static int    *A132075_L    = NULL;  /* accepted terms                    */
static size_t  A132075_len  = 0;
static size_t  A132075_cap  = 0;
static size_t  A132075_row  = 1;     /* next A088643 row to examine        */

static unsigned char *A132075_isp = NULL;
static size_t         A132075_plim = 0;

static void A132075_sieve(size_t lim)
{
    if (lim <= A132075_plim) return;
    size_t nl = A132075_plim ? A132075_plim : 64;
    while (nl < lim) nl *= 2;
    unsigned char *p = (unsigned char *)malloc(nl + 1);
    if (!p) exit(1);
    for (size_t i = 0; i <= nl; ++i) p[i] = 1;
    p[0] = 0; p[1] = 0;
    for (size_t i = 2; i * i <= nl; ++i)
        if (p[i])
            for (size_t j = i * i; j <= nl; j += i) p[j] = 0;
    free(A132075_isp);
    A132075_isp = p;
    A132075_plim = nl;
}

static void A132075_store(const int *row, size_t k)
{
    if (k > A132075_cap) {
        size_t nc = A132075_cap ? A132075_cap : 16;
        while (nc < k) nc *= 2;
        int *q = (int *)realloc(A132075_L, nc * sizeof(int));
        if (!q) exit(1);
        A132075_L = q;
        A132075_cap = nc;
    }
    for (size_t i = 0; i < k; ++i) A132075_L[i] = row[i];
    A132075_len = k;
}

/* Generate row r of A088643, reversed truncated to r/4 terms; extend list. */
static void A132075_process_row(size_t r)
{
    size_t k = r / 4;
    if (k <= A132075_len) return;          /* cannot extend */
    A132075_sieve(2 * r + 2);

    int *nx  = (int *)malloc((r + 1) * sizeof(int));
    int *pv  = (int *)malloc((r + 1) * sizeof(int));
    int *row = (int *)malloc((r + 1) * sizeof(int));
    if (!nx || !pv || !row) exit(1);

    /* descending linked list of unused numbers 1..r-1, sentinel head = r */
    for (size_t m = 1; m <= r; ++m) {
        nx[m] = (int)m - 1;
        pv[m] = (int)m + 1;
    }
    size_t len = 0;
    int prev = (int)r;
    row[len++] = prev;
    for (;;) {
        int m = nx[r];
        while (m != 0 && !A132075_isp[prev + m]) m = nx[m];
        if (m == 0) break;
        nx[pv[m]] = nx[m];
        if (nx[m] != 0) pv[nx[m]] = pv[m];
        row[len++] = m;
        prev = m;
    }

    if (len == r) {
        int *t = (int *)malloc(k * sizeof(int));
        if (!t) exit(1);
        for (size_t i = 0; i < k; ++i) t[i] = row[r - 1 - i];
        int ok = 1;
        for (size_t i = 0; i < A132075_len; ++i)
            if (t[i] != A132075_L[i]) { ok = 0; break; }
        if (ok) A132075_store(t, k);
        free(t);
    }
    free(nx);
    free(pv);
    free(row);
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (A132075_len == 0) {
        int init[3] = {1, 2, 3};
        A132075_store(init, 3);
    }
    while (A132075_len < (size_t)n) {
        A132075_process_row(A132075_row);
        A132075_row++;
    }
    return (seq_t)A132075_L[n - 1];
}
