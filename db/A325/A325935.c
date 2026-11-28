/*
 * A325935  Numbers k such that A000587(k) is divisible by k.
 * https://oeis.org/A325935
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, hard, more
 * Formula:   search over k = 1, 2, 3, ... for k | A000587(k), computing
 *            A000587(k) mod p^e for each prime power p^e || k. L(x^n) =
 *            A000587(n) with L((x)_k) = (-1)^k, and L((x)_p g(x-p)) = (-1)^p
 *            L(g) give: (1) a(n+p) == a(n+1) - a(n) (mod p) [Touchard], so
 *            a(c*p) == Delta^c a(0) (mod p); (2) with Psi(x) = (x)...
 * Range:     u8 n <= 3, u16 n <= 9, u32 n <= 9, u64 n <= 9, u128 n <= 9,
 *            big any n
 * Validated: partial, pass, 9 terms through n = 9 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

/* out[0..L] = A000587(0..L) mod m via the Aitken-type array */
static void A325935_cb_mod(uint64_t L, uint64_t m, uint64_t *out) {
    uint64_t *row = (uint64_t *)malloc((size_t)(L + 2) * sizeof(uint64_t));
    uint64_t t, k;
    row[0] = 1 % m;
    out[0] = row[0];
    for (t = 0; t < L; t++) {
        uint64_t carry = (m - row[t]) % m;
        for (k = 0; k <= t; k++) {
            uint64_t old = row[k];
            row[k] = carry;
            carry += old;
            if (carry >= m) carry -= m;
        }
        row[t + 1] = carry;
        out[t + 1] = row[0];
    }
    free(row);
}

/* is A000587(k) == 0 (mod p^e)? */
static bool A325935_pp_zero(uint64_t p, int e, uint64_t k) {
    uint64_t M = 1, r, R, i, j, m;
    uint64_t *f, *P, *tmp, *arr;
    uint64_t fdeg, pdeg;
    bool res;
    int t;
    for (t = 0; t < e; t++) M *= p;
    r = (uint64_t)(2 * e - 1);
    R = r * p;
    /* falling factorial (x)_p mod M */
    f = (uint64_t *)calloc((size_t)(p + 1), sizeof(uint64_t));
    f[0] = 1 % M;
    fdeg = 0;
    for (i = 0; i < p; i++) {
        uint64_t im = i % M;
        f[fdeg + 1] = 0;
        for (j = fdeg + 1; j > 0; j--)
            f[j] = (f[j - 1] + (M - (im * f[j]) % M)) % M;
        f[0] = (M - (im * f[0]) % M) % M;
        fdeg++;
    }
    if (p % 2 == 1) f[0] = (f[0] + 1) % M;
    else f[0] = (f[0] + M - 1) % M;
    /* P = Psi^r */
    P = (uint64_t *)calloc((size_t)(R + 1), sizeof(uint64_t));
    tmp = (uint64_t *)calloc((size_t)(R + 1), sizeof(uint64_t));
    P[0] = 1 % M;
    pdeg = 0;
    for (t = 0; t < (int)r; t++) {
        for (i = 0; i <= pdeg + p; i++) tmp[i] = 0;
        for (i = 0; i <= pdeg; i++) {
            if (!P[i]) continue;
            for (j = 0; j <= p; j++)
                tmp[i + j] = (tmp[i + j] + P[i] * f[j]) % M;
        }
        pdeg += p;
        for (i = 0; i <= pdeg; i++) P[i] = tmp[i];
    }
    arr = (uint64_t *)malloc((size_t)(k + 1 > R ? k + 1 : R) * sizeof(uint64_t));
    if (k < R) {
        A325935_cb_mod(k, M, arr);
    } else {
        A325935_cb_mod(R - 1, M, arr);
        for (m = 0; m + R <= k; m++) {
            uint64_t s = 0;
            for (i = 0; i < R; i++) {
                s += P[i] * arr[m + i];
                if ((i & 1023) == 1023) s %= M;
            }
            s %= M;
            arr[m + R] = (M - s) % M;
        }
    }
    res = (arr[k] == 0);
    free(arr);
    free(tmp);
    free(P);
    free(f);
    return res;
}

static uint64_t *A325935_found = NULL;
static size_t A325935_nfound = 0;
static uint64_t A325935_lim = 0;

static void A325935_search(uint64_t N) {
    uint32_t *spf = (uint32_t *)calloc((size_t)(N + 1), sizeof(uint32_t));
    bool *good = (bool *)malloc((size_t)(N + 1) * sizeof(bool));
    uint64_t *A = (uint64_t *)malloc((size_t)(N + 2) * sizeof(uint64_t));
    uint64_t i, j, p, k, n;
    size_t cap = 16;
    for (i = 2; i <= N; i++)
        if (!spf[i])
            for (j = i; j <= N; j += i)
                if (!spf[j]) spf[j] = (uint32_t)i;
    for (i = 0; i <= N; i++) good[i] = true;

    for (p = 2; p <= N; p++) {
        uint64_t C, costA, costB;
        if (spf[p] != p) continue;
        C = N / p;
        costA = p * p + N;
        costB = C * C;
        if (costA <= costB) {
            A325935_cb_mod(p - 1, p, A);
            for (n = p; n <= N; n++) {
                uint64_t v = A[n - p + 1] + p - A[n - p];
                if (v >= p) v -= p;
                A[n] = v;
            }
            for (k = p; k <= N; k += p)
                if (A[k]) good[k] = false;
        } else {
            uint64_t c;
            A325935_cb_mod(C, p, A);
            for (c = 0; c <= C; c++) {
                if (c >= 1 && A[0] != 0) good[c * p] = false;
                for (i = 0; i + c < C; i++) {
                    uint64_t v = A[i + 1] + p - A[i];
                    if (v >= p) v -= p;
                    A[i] = v;
                }
            }
        }
    }

    if (A325935_found) free(A325935_found);
    A325935_found = (uint64_t *)malloc(cap * sizeof(uint64_t));
    A325935_nfound = 0;
    for (k = 1; k <= N; k++) {
        bool ok = good[k];
        if (ok && k > 1) {
            uint64_t x = k;
            while (x > 1 && ok) {
                uint64_t q = spf[x];
                int e = 0;
                while (x % q == 0) { x /= q; e++; }
                if (e >= 2 && !A325935_pp_zero(q, e, k)) ok = false;
            }
        }
        if (ok) {
            if (A325935_nfound == cap) {
                cap *= 2;
                A325935_found = (uint64_t *)realloc(A325935_found, cap * sizeof(uint64_t));
            }
            A325935_found[A325935_nfound++] = k;
        }
    }
    free(A);
    free(good);
    free(spf);
}

seq_t a(idx_t n) {
    while ((idx_t)A325935_nfound < n) {
        A325935_lim = A325935_lim ? A325935_lim * 2 : 1024;
        A325935_search(A325935_lim);
    }
    return (seq_t)A325935_found[n - 1];
}
