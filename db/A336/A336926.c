/*
 * A336926  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A335880(1+sigma(i)) = A335880(1+sigma(j)), for all i, j >= 1.
 * https://oeis.org/A336926
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth transform of the pair
 *            [down(1+sigma(n)), up(1+sigma(n))], where down(k)/up(k) count
 *            steps k -> k - k/lpf(k) (resp. k + k/lpf(k)) until a power of 2
 *            (A329697, A331410); computed by scanning n=1..N and numbering
 *            distinct pairs by first appearance
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t A336926_lpf(uint64_t m)
{
    uint64_t largest = 1;
    while ((m & 1ULL) == 0) { largest = 2; m >>= 1; }
    for (uint64_t f = 3; f <= m / f; f += 2) {
        if (m % f == 0) {
            largest = f;
            while (m % f == 0) m /= f;
        }
    }
    if (m > 1) largest = m;
    return largest;
}

static uint64_t A336926_down(uint64_t k)
{
    uint64_t c = 0;
    while (k & (k - 1)) {
        uint64_t p = A336926_lpf(k);
        k -= k / p;
        c++;
    }
    return c;
}

static uint64_t A336926_up(uint64_t k)
{
    uint64_t c = 0;
    while (k & (k - 1)) {
        uint64_t p = A336926_lpf(k);
        k += k / p;
        c++;
    }
    return c;
}

static uint64_t A336926_sigma(uint64_t n)
{
    uint64_t s = 1;
    while ((n & 1ULL) == 0 && n > 0) {
        /* handle factor 2 */
        uint64_t t = 1, pw = 1;
        while ((n & 1ULL) == 0) { n >>= 1; pw <<= 1; t += pw; }
        s *= t;
    }
    for (uint64_t p = 3; p <= n / p; p += 2) {
        if (n % p == 0) {
            uint64_t t = 1, pw = 1;
            while (n % p == 0) { n /= p; pw *= p; t += pw; }
            s *= t;
        }
    }
    if (n > 1) s *= (n + 1);
    return s;
}

static uint32_t *A336926_ids = 0;
static uint64_t A336926_cnt = 0, A336926_cap = 0;
static uint64_t *A336926_pa = 0, *A336926_pb = 0;
static uint64_t A336926_np = 0, A336926_pcap = 0;

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (n > A336926_cap) {
        uint64_t nc = A336926_cap ? A336926_cap : 1024;
        while (nc < n) nc *= 2;
        A336926_ids = (uint32_t *)realloc(A336926_ids, nc * sizeof(uint32_t));
        A336926_cap = nc;
    }
    while (A336926_cnt < n) {
        uint64_t k = A336926_cnt + 1;
        uint64_t m = A336926_sigma(k) + 1;
        uint64_t x = A336926_down(m);
        uint64_t y = A336926_up(m);
        uint64_t i;
        for (i = 0; i < A336926_np; i++)
            if (A336926_pa[i] == x && A336926_pb[i] == y) break;
        if (i == A336926_np) {
            if (A336926_np == A336926_pcap) {
                A336926_pcap = A336926_pcap ? A336926_pcap * 2 : 256;
                A336926_pa = (uint64_t *)realloc(A336926_pa, A336926_pcap * sizeof(uint64_t));
                A336926_pb = (uint64_t *)realloc(A336926_pb, A336926_pcap * sizeof(uint64_t));
            }
            A336926_pa[i] = x;
            A336926_pb[i] = y;
            A336926_np++;
        }
        A336926_ids[A336926_cnt] = (uint32_t)(i + 1);
        A336926_cnt++;
    }
    return (seq_t)A336926_ids[n - 1];
}
