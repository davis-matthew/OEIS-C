/*
 * A306499  a(n) is the smallest prime p such that Sum_{primes q <= p}
 *          Kronecker(A003658(n),q) > 0, or 0 if no such prime exists.
 * https://oeis.org/A306499
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = smallest prime p with Sum_{primes q<=p} Kronecker(D,q) >
 *            0, D = A003658(n); computed by a segmented prime sieve with a
 *            running character sum (0 if none found within the search bound)
 * Range:     u8 n <= 1, u16 n <= 1, u32 n <= 3044, u64 n <= 3044,
 *            u128 n <= 3044, big any n
 * Validated: full, pass, 3044 terms through n = 3044 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

static bool A003658_is_squarefree(seq_t n) {
    seq_t i;
    for (i = 2; i <= n / i; i++) {
        if (n % (i * i) == 0) return false;
    }
    return true;
}

static bool A003658_is_fd(seq_t k) {
    seq_t r = k % 4;
    if (r == 1) return A003658_is_squarefree(k);
    if (r == 0) {
        seq_t d = k / 4;
        seq_t dm = d % 4;
        if ((dm == 2 || dm == 3) && A003658_is_squarefree(d)) return true;
    }
    return false;
}

static seq_t A003658_a(idx_t n) {
    idx_t count = 0;
    seq_t k = 0;
    while (count < n) {
        k++;
        if (A003658_is_fd(k)) count++;
    }
    return k;
}

/* SHARED_HELPER: Kronecker symbol (a/n) for positive a and n */
static int A306499_kron(long long a, long long n) {
    int res = 1;
    if (n <= 0) return 0;
    while ((n & 1) == 0) {
        n >>= 1;
        if ((a & 1) == 0) return 0;
        if ((a & 7) == 3 || (a & 7) == 5) res = -res;
    }
    a %= n;
    while (a != 0) {
        while ((a & 1) == 0) {
            a >>= 1;
            if ((n & 7) == 3 || (n & 7) == 5) res = -res;
        }
        long long t = a; a = n; n = t;
        if ((a & 3) == 3 && (n & 3) == 3) res = -res;
        a %= n;
    }
    return n == 1 ? res : 0;
}

seq_t a(idx_t n) {
    long long D = (long long)A003658_a(n);
    long long s = 0;
    long long r;
    signed char *chi;
    const uint32_t BASE_LIM = 200000;
    char *sv;
    uint32_t *bp;
    size_t nb = 0, i;
    uint64_t low;
    const uint64_t S = 1u << 16; /* odd numbers per segment */
    seq_t result = 0;
    bool found = false;

    s = A306499_kron(D, 2);
    if (s > 0) return (seq_t)2;

    chi = (signed char *)malloc((size_t)D);
    for (r = 0; r < D; r++) chi[r] = (signed char)(r == 0 ? 0 : A306499_kron(D, r));

    /* base primes up to BASE_LIM */
    sv = (char *)malloc(BASE_LIM + 1);
    bp = (uint32_t *)malloc(sizeof(uint32_t) * 20000);
    for (i = 0; i <= BASE_LIM; i++) sv[i] = 1;
    for (i = 2; i <= BASE_LIM; i++) {
        if (sv[i]) {
            bp[nb++] = (uint32_t)i;
            if ((uint64_t)i * i <= BASE_LIM) {
                size_t j;
                for (j = i * i; j <= BASE_LIM; j += i) sv[j] = 0;
            }
        }
    }
    free(sv);

    {
        char *seg = (char *)malloc((size_t)S);
        for (low = 3; !found; low += 2 * S) {
            uint64_t high = low + 2 * S; /* exclusive */
            size_t k;
            for (k = 0; k < S; k++) seg[k] = 1;
            for (i = 1; i < nb; i++) {
                uint64_t b = bp[i];
                uint64_t st;
                if (b * b >= high) break;
                if (b * b >= low) st = b * b;
                else {
                    st = ((low + b - 1) / b) * b;
                    if ((st & 1) == 0) st += b;
                }
                for (; st < high; st += 2 * b) seg[(st - low) >> 1] = 0;
            }
            for (k = 0; k < S; k++) {
                if (seg[k]) {
                    uint64_t q = low + 2 * (uint64_t)k;
                    s += chi[q % (uint64_t)D];
                    if (s > 0) {
                        result = (seq_t)q;
                        found = true;
                        break;
                    }
                }
            }
            if (low > 40000000000ULL) break;
        }
        free(seg);
    }
    free(bp);
    free(chi);
    return result;
}
