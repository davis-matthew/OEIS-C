/*
 * A152768  Records in A139251.
 * https://oeis.org/A152768
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th record (strict left-to-right maximum) of A139251,
 *            where A139251: b(0)=0; b(2^i)=2^i; for n=2^i+j, 0<j<2^i:
 *            b(n)=2*b(j)+b(j+1). Computed by building b up to a doubling
 *            bound and scanning for records
 * Range:     u8 n <= 16, u16 n <= 51, u32 n <= 51, u64 n <= 51, u128 n <= 51,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 51 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t *A152768_arr = NULL;
static size_t A152768_len = 0;   /* arr holds indices 0..len-1 */

static void A152768_build(size_t N)
{
    seq_t *arr = mem_new(seq_t, N + 1);
    if (!arr) return;
    if (A152768_arr) mem_free(A152768_arr);
    arr[0] = (seq_t)0;
    size_t pw = 1;
    for (size_t k = 1; k <= N; ++k) {
        if ((k & (k - 1)) == 0) {
            arr[k] = (seq_t)k;
            pw = k;
        } else {
            size_t j = k - pw;
            arr[k] = (seq_t)2 * arr[j] + arr[j + 1];
        }
    }
    A152768_arr = arr;
    A152768_len = N + 1;
}

seq_t a(idx_t n)
{
    size_t N = A152768_len ? A152768_len - 1 : 1024;
    if (!A152768_arr) A152768_build(N);
    for (;;) {
        if (!A152768_arr) return (seq_t)0;
        seq_t mx = (seq_t)0;
        idx_t cnt = 0;
        for (size_t k = 1; k < A152768_len; ++k) {
            if (A152768_arr[k] > mx) {
                mx = A152768_arr[k];
                ++cnt;
                if (cnt == n) return mx;
            }
        }
        if (N >= ((size_t)1 << 26)) return (seq_t)0;
        N *= 2;
        A152768_build(N);
    }
}
