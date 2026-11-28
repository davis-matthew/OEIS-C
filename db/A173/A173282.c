/*
 * A173282  Partial sums of A001190.
 * https://oeis.org/A173282
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..n} A001190(i), where A001190(2n-1) =
 *            Sum_{k=1..n} A001190(k)*A001190(2n-k), A001190(2n) =
 *            Sum_{k=1..n-1} A001190(k)*A001190(2n-k) +
 *            A001190(n)*(A001190(n)+1)/2, A001190(0)=0, A001190(1)=1
 * Range:     u8 n <= 10, u16 n <= 17, u32 n <= 30, u64 n <= 34, u128 n <= 34,
 *            big any n
 * Validated: partial, pass, 35 terms through n = 34 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A173282_memo = NULL;
static idx_t A173282_cap = 0;
static idx_t A173282_len = 0;
static seq_t *A173282_sums = NULL;

static void A173282_grow(idx_t n) {
    if (A173282_memo == NULL) {
        A173282_cap = 16;
        A173282_memo = mem_new(seq_t, A173282_cap);
        A173282_sums = mem_new(seq_t, A173282_cap);
        A173282_memo[0] = 0;
        A173282_memo[1] = 1;
        A173282_sums[0] = 0;
        A173282_sums[1] = 1;
        A173282_len = 2;
    }
    if (n < A173282_len) return;

    idx_t newcap = A173282_cap;
    while (newcap <= n) newcap *= 2;
    if (newcap != A173282_cap) {
        seq_t *nm = mem_new(seq_t, newcap);
        seq_t *ns = mem_new(seq_t, newcap);
        for (idx_t i = 0; i < A173282_len; i++) {
            nm[i] = A173282_memo[i];
            ns[i] = A173282_sums[i];
        }
        mem_free(A173282_memo);
        mem_free(A173282_sums);
        A173282_memo = nm;
        A173282_sums = ns;
        A173282_cap = newcap;
    }

    for (idx_t i = A173282_len; i <= n; i++) {
        seq_t result = 0;
        if (i % 2 == 1) {
            idx_t k = (i - 1) / 2;
            for (idx_t j = 1; j <= k; j++) {
                result = result + A173282_memo[j] * A173282_memo[i - j];
            }
        } else {
            idx_t k = i / 2;
            for (idx_t j = 1; j < k; j++) {
                result = result + A173282_memo[j] * A173282_memo[i - j];
            }
            seq_t ak = A173282_memo[k];
            result = result + ak * (ak + 1) / 2;
        }
        A173282_memo[i] = result;
        A173282_sums[i] = A173282_sums[i - 1] + result;
    }
    A173282_len = n + 1;
}

seq_t a(idx_t n) {
    A173282_grow(n);
    return A173282_sums[n];
}
