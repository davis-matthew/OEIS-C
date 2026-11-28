/*
 * A277332  a(n) = A253565(A003714(n)).
 * https://oeis.org/A277332
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A253565(A003714(n)); A003714 = fibbinary numbers
 *            (Zeckendorf digits read as binary), A253565(0)=1, A253565(1)=2,
 *            A253565(2m)=A253550(A253565(m)),
 *            A253565(2m+1)=A253560(A253565(m))
 * Range:     u8 n <= 24, u16 n <= 155, u32 n <= 3192, u64 n <= 10946,
 *            u128 n <= 10946, big any n
 * Validated: full, pass, 10947 terms through n = 10946 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

#define A277332_MAXP 140

static uint32_t A277332_primes[A277332_MAXP];
static bool A277332_ready = false;

static void A277332_init(void)
{
    int cnt = 0;
    uint32_t c = 2;
    while (cnt < A277332_MAXP) {
        bool ok = true;
        for (int i = 0; i < cnt; ++i) {
            if ((uint32_t)A277332_primes[i] * A277332_primes[i] > c) break;
            if (c % A277332_primes[i] == 0) { ok = false; break; }
        }
        if (ok) A277332_primes[cnt++] = c;
        ++c;
    }
    A277332_ready = true;
}

static uint64_t A277332_fibbinary(uint64_t n)
{
    uint64_t f[92];
    int k, i;
    uint64_t rem = n;
    uint64_t result = 0;
    f[0] = 1;
    f[1] = 2;
    k = 2;
    while (k < 92 && f[k - 1] <= rem) {
        f[k] = f[k - 1] + f[k - 2];
        k++;
    }
    for (i = k - 1; i >= 0; i--) {
        result = result * 2;
        if (f[i] <= rem) {
            rem -= f[i];
            result = result + 1;
        }
    }
    return result;
}

static seq_t A277332_perm(uint64_t n)
{
    if (n == 0) return (seq_t)1;
    if (!A277332_ready) A277332_init();

    int e[A277332_MAXP + 2];
    for (int i = 0; i < A277332_MAXP + 2; ++i) e[i] = 0;

    int top = 63;
    while (!((n >> top) & 1)) --top;

    int g = 0;
    e[0] = 1;

    for (int b = top - 1; b >= 0; --b) {
        if ((n >> b) & 1) {
            e[g]++;
        } else {
            e[g]--;
            e[g + 1]++;
            g++;
        }
    }

    seq_t result = (seq_t)1;
    for (int i = 0; i <= g; ++i) {
        for (int k = 0; k < e[i]; ++k)
            result *= (seq_t)A277332_primes[i];
    }
    return result;
}

seq_t a(idx_t n)
{
    return A277332_perm(A277332_fibbinary((uint64_t)n));
}
