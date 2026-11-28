/*
 * A130642  Numbers n such that 1 + Sum{k=1..n/2} A001223(2k-1)*(-1)^k = 0.
 * https://oeis.org/A130642
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th even m such that 1 + Sum_{k=1..m/2}
 *            (-1)^k*A001223(2k-1) = 0, where A001223(j) =
 *            prime(j+1)-prime(j); found by a sieve scan with a doubling limit
 * Range:     u8 n <= 6, u16 n <= 25, u32 n <= 38, u64 n <= 38, u128 n <= 38,
 *            big any n
 * Validated: partial, pass, 38 terms through n = 38 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *a130642_found = NULL;
static size_t a130642_cnt = 0;
static uint64_t a130642_lim = 0;

static void a130642_scan(uint64_t lim)
{
    unsigned char *comp = (unsigned char *)calloc((size_t)lim + 1, 1);
    uint64_t i, j, prev = 0, idx = 0;
    long long sum = 1;
    size_t cap = 64, c = 0;
    uint64_t *arr;
    if (!comp) return;
    arr = (uint64_t *)malloc(cap * sizeof(uint64_t));
    if (!arr) { free(comp); return; }
    for (i = 2; i * i <= lim; i++)
        if (!comp[i])
            for (j = i * i; j <= lim; j += i) comp[j] = 1;
    for (i = 2; i <= lim; i++) {
        if (comp[i]) continue;
        idx++;
        if (idx % 2 == 1) {
            prev = i;
        } else {
            long long g = (long long)(i - prev);
            if ((idx / 2) % 2 == 1) sum -= g; else sum += g;
            if (sum == 0) {
                if (c == cap) {
                    uint64_t *t;
                    cap *= 2;
                    t = (uint64_t *)realloc(arr, cap * sizeof(uint64_t));
                    if (!t) { free(arr); free(comp); return; }
                    arr = t;
                }
                arr[c++] = idx;
            }
        }
    }
    free(comp);
    free(a130642_found);
    a130642_found = arr;
    a130642_cnt = c;
    a130642_lim = lim;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    while (a130642_cnt < n) {
        uint64_t old = a130642_lim;
        a130642_scan(old ? old * 2 : 1u << 20);
        if (a130642_lim == old) return (seq_t)0;
    }
    return (seq_t)a130642_found[n - 1];
}
