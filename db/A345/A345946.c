/*
 * A345946  Prime powers k that have such a proper divisor d for which
 *          A002034(d) = A002034(k).
 * https://oeis.org/A345946
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime power p^k (k>=2) with A002034(p^(k-1)) =
 *            A002034(p^k); found by enumerating (p,k), k >= p+1, up to a
 *            growing bound and sorting
 * Range:     u8 none, u16 n <= 9, u32 n <= 22, u64 n <= 29, u128 n <= 29,
 *            big any n
 * Validated: partial, pass, 29 terms through n = 29 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"

/* Kempner value of p^k: smallest m with p^k | m! (p prime) */
static unsigned long long A345946_kemp(unsigned long long p, unsigned long long k) {
    unsigned long long cnt = 0, m = 0;
    while (cnt < k) {
        m += p;
        unsigned long long t = m;
        while (t % p == 0) { t /= p; cnt++; }
    }
    return m;
}

static bool A345946_isprime(unsigned long long p) {
    if (p < 2) return false;
    for (unsigned long long d = 2; d * d <= p; d++)
        if (p % d == 0) return false;
    return true;
}

seq_t a(idx_t n) {
    const long long CAP = 4096;
    seq_t *arr = mem_new(seq_t, CAP);
    seq_t X = 1024;
    seq_t result = 0;
    for (;;) {
        long long cnt = 0;
        for (unsigned long long p = 2;; p++) {
            if (!A345946_isprime(p)) continue;
            seq_t pw = 1;
            bool ok = true;
            for (unsigned long long k = 1; k <= p + 1; k++) {
                if (pw > X / (seq_t)p) { ok = false; break; }
                pw *= (seq_t)p;
            }
            if (!ok) break;
            unsigned long long k = p + 1;
            for (;;) {
                if (A345946_kemp(p, k - 1) == A345946_kemp(p, k)) {
                    if (cnt < CAP) arr[cnt++] = pw;
                }
                if (pw > X / (seq_t)p) break;
                pw *= (seq_t)p;
                k++;
            }
        }
        if ((seq_t)cnt >= (seq_t)n) {
            /* insertion sort */
            for (long long i = 1; i < cnt; i++) {
                seq_t v = arr[i];
                long long j = i - 1;
                while (j >= 0 && arr[j] > v) { arr[j + 1] = arr[j]; j--; }
                arr[j + 1] = v;
            }
            result = arr[(long long)(n - 1)];
            break;
        }
        seq_t Xn = X * 16;
        if (Xn / 16 != X || Xn <= X) break; /* overflow of seq_t */
        X = Xn;
    }
    mem_free(arr);
    return result;
}
