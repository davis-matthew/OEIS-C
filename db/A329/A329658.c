/*
 * A329658  Numbers that are sums of consecutive centered dodecahedral numbers
 *          (A005904).
 * https://oeis.org/A329658
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th smallest distinct value of Sum_{k=i..j} A005904(k),
 *            0<=i<=j; computed by generating all such sums <= X (doubling X),
 *            sorting, removing duplicates
 * Range:     u8 n <= 1, u16 n <= 45, u32 n <= 46, u64 n <= 46, u128 n <= 46,
 *            big any n
 * Validated: partial, pass, 46 terms through n = 46 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t A005904_a(idx_t n) {
    seq_t s_n = (seq_t)n;
    seq_t term1 = 2 * s_n + 1;
    seq_t term2 = 5 * s_n * s_n + 5 * s_n + 1;
    return term1 * term2;
}

static void sums_msort(seq_t *v, size_t cnt) {
    seq_t *tmp = mem_new(seq_t, cnt + 1);
    for (size_t w = 1; w < cnt; w *= 2) {
        for (size_t lo = 0; lo < cnt; lo += 2 * w) {
            size_t mid = lo + w < cnt ? lo + w : cnt;
            size_t hi = lo + 2 * w < cnt ? lo + 2 * w : cnt;
            size_t i = lo, j = mid, k = lo;
            while (i < mid && j < hi) {
                if (v[j] < v[i]) tmp[k++] = v[j++];
                else tmp[k++] = v[i++];
            }
            while (i < mid) tmp[k++] = v[i++];
            while (j < hi) tmp[k++] = v[j++];
        }
        for (size_t t = 0; t < cnt; t++) v[t] = tmp[t];
    }
    mem_free(tmp);
}

seq_t a(idx_t n) {
    seq_t X = 1000;
    for (;;) {
        size_t cap = 1024, cnt = 0;
        seq_t *v = mem_new(seq_t, cap);
        for (idx_t i = 0;; i++) {
            if (A005904_a(i) > X) break;
            seq_t s = 0;
            for (idx_t j = i;; j++) {
                s += A005904_a(j);
                if (s > X) break;
                if (cnt == cap) {
                    cap *= 2;
                    v = mem_resize(seq_t, v, cap);
                }
                v[cnt++] = s;
            }
        }
        sums_msort(v, cnt);
        size_t u = 0;
        for (size_t t = 0; t < cnt; t++) {
            if (u == 0 || v[t] != v[u - 1]) v[u++] = v[t];
        }
        if ((idx_t)u >= n) {
            seq_t r = v[n - 1];
            mem_free(v);
            return r;
        }
        mem_free(v);
        seq_t X2 = X * 2;
        if (X2 < X) return 0;
        X = X2;
    }
}
