/*
 * A154274  Primes of the form: nonprime(prime(n)) - (-1)^n.
 * https://oeis.org/A154274
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime among the numbers nonprime(prime(k)) - (-1)^k,
 *            k = 1, 2, ...; where nonprime(1)=0, nonprime(m)=A018252(m-1)
 *            (A141468). Computed by a sieve, doubling the limit
 * Range:     u8 n <= 14, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t *a154274_res = NULL;
static size_t a154274_cnt = 0;

static void a154274_build(uint64_t L)
{
    unsigned char *comp = (unsigned char *)calloc((size_t)L + 3, 1);
    uint64_t *np, *out;
    size_t nn = 0, no = 0, i, k;
    uint64_t j, p;
    if (!comp) return;
    comp[0] = 1; comp[1] = 1;
    for (j = 2; j * j <= L + 2; j++)
        if (!comp[j])
            for (p = j * j; p <= L + 2; p += j) comp[p] = 1;
    np = (uint64_t *)malloc((size_t)(L + 2) * sizeof(uint64_t));
    out = (uint64_t *)malloc((size_t)(L + 2) * sizeof(uint64_t));
    if (!np || !out) { free(comp); free(np); free(out); return; }
    np[nn++] = 0;
    for (j = 1; j <= L; j++)
        if (comp[j]) np[nn++] = j;   /* 1 and composites */
    /* comp[1] set => 1 included; primes excluded */
    k = 0;
    for (j = 2; j <= L; j++) {
        if (comp[j]) continue;
        k++;                          /* j = prime(k) */
        if (j > nn) break;
        {
            uint64_t v = np[j - 1];
            if (k & 1) v += 1; else v -= 1;
            if (v >= 2 && !comp[v]) out[no++] = v;
        }
    }
    (void)i;
    free(comp);
    free(np);
    free(a154274_res);
    a154274_res = out;
    a154274_cnt = no;
}

seq_t a(idx_t n)
{
    static uint64_t lim = 0;
    if (n < 1) return (seq_t)0;
    while (a154274_cnt < (size_t)n) {
        lim = lim ? lim * 2 : 1024;
        a154274_build(lim);
        if (!a154274_res) return (seq_t)0;
    }
    return (seq_t)a154274_res[n - 1];
}
