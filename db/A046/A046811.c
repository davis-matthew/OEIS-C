/*
 * A046811  Numbers (with nonzero digits only) where A046810 increases.
 * https://oeis.org/A046811
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   search. Go through digit multisets (digits 1-9) in increasing
 *            numeric order of their smallest arrangement, count the prime
 *            anagrams of each (A046810), and output the numbers where that
 *            count sets a new record. Multisets whose upper bound or expected
 *            prime count cannot beat the current record are...
 * Range:     u8 n <= 5, u16 n <= 15, u32 n <= 86, u64 n <= 86, u128 n <= 86,
 *            big any n
 * Validated: full, pass, 86 terms through n = 86 (2026-11-26)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/is_prime_u64.h"

static uint64_t A046811_redc(unsigned __int128 T, uint64_t n, uint64_t ni)
{
    uint64_t m = (uint64_t)T * ni;
    uint64_t r = (uint64_t)((T + (unsigned __int128)m * n) >> 64);
    return r >= n ? r - n : r;
}

static bool A046811_isp(uint64_t n)
{
    static const uint32_t sp[] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53};
    for (int i = 0; i < 16; i++) {
        if (n == sp[i]) return true;
        if (n % sp[i] == 0) return false;
    }
    if (n < 2) return false;
    if (n < 59ULL * 59ULL) return true;
    if (n >= (1ULL << 62)) return is_prime_u64(n);

    static const uint64_t b3[] = {2,7,61};
    static const uint64_t b5[] = {2,3,5,7,11};
    static const uint64_t b6[] = {2,3,5,7,11,13};
    static const uint64_t b7[] = {2,3,5,7,11,13,17};
    const uint64_t *bases; int nb;
    if (n < 4759123141ULL) { bases = b3; nb = 3; }
    else if (n < 2152302898747ULL) { bases = b5; nb = 5; }
    else if (n < 3474749660383ULL) { bases = b6; nb = 6; }
    else if (n < 341550071728321ULL) { bases = b7; nb = 7; }
    else return is_prime_u64(n);

    uint64_t inv = n;
    for (int i = 0; i < 5; i++) inv *= 2 - n * inv;
    uint64_t ni = (uint64_t)0 - inv;
    uint64_t r1 = (uint64_t)((((unsigned __int128)1) << 64) % n);
    uint64_t r2 = (uint64_t)(((unsigned __int128)r1 * r1) % n);
    uint64_t one = r1, mone = n - r1;

    uint64_t d = n - 1; int s = 0;
    while ((d & 1) == 0) { d >>= 1; s++; }

    for (int b = 0; b < nb; b++) {
        uint64_t am = A046811_redc((unsigned __int128)bases[b] * r2, n, ni);
        uint64_t x = one, e = d, p = am;
        while (e) {
            if (e & 1) x = A046811_redc((unsigned __int128)x * p, n, ni);
            p = A046811_redc((unsigned __int128)p * p, n, ni);
            e >>= 1;
        }
        if (x == one || x == mone) continue;
        bool ok = false;
        for (int r = 1; r < s; r++) {
            x = A046811_redc((unsigned __int128)x * x, n, ni);
            if (x == mone) { ok = true; break; }
        }
        if (!ok) return false;
    }
    return true;
}

static void A046811_perm(int pos, int len, int *cnt, uint64_t cur,
                         int last, uint64_t *res)
{
    if (pos == len) {
        if (A046811_isp(cur * 10 + (uint64_t)last)) (*res)++;
        return;
    }
    for (int d = 1; d <= 9; d++) {
        if (cnt[d] == 0) continue;
        cnt[d]--;
        A046811_perm(pos + 1, len, cnt, cur * 10 + (uint64_t)d, last, res);
        cnt[d]++;
    }
}

static uint64_t A046811_count(int *cnt, int len)
{
    if (len == 1) {
        for (int d = 1; d <= 9; d++)
            if (cnt[d]) return A046811_isp((uint64_t)d) ? 1 : 0;
        return 0;
    }
    uint64_t res = 0;
    static const int lasts[4] = {1,3,7,9};
    for (int k = 0; k < 4; k++) {
        int d = lasts[k];
        if (cnt[d] == 0) continue;
        cnt[d]--;
        A046811_perm(0, len - 1, cnt, 0, d, &res);
        cnt[d]++;
    }
    return res;
}

seq_t a(idx_t n)
{
    static uint64_t cache[256];
    static idx_t ncache = 0;
    static int L = 1;
    static int dig[20];
    static bool init = false;
    static bool have_best = false;
    static uint64_t best = 0;
    static uint64_t fact[20];

    if (n < 1) return 0;
    if (!init) {
        for (int i = 0; i < 20; i++) dig[i] = 1;
        fact[0] = 1;
        for (int i = 1; i < 20; i++) fact[i] = fact[i - 1] * (uint64_t)i;
        init = true;
    }
    while (ncache < n && ncache < 256 && L <= 19) {
        int cnt[10] = {0};
        int sum = 0;
        for (int i = 0; i < L; i++) { cnt[dig[i]]++; sum += dig[i]; }

        bool process = true;
        if (L > 1 && sum % 3 == 0) process = !have_best; /* count is 0 */
        if (process && have_best && L > 1) {
            /* upper bound: arrangements ending in 1,3,7,9 */
            uint64_t upper = 0;
            static const int lasts[4] = {1,3,7,9};
            for (int k = 0; k < 4; k++) {
                int d = lasts[k];
                if (cnt[d] == 0) continue;
                cnt[d]--;
                uint64_t m = fact[L - 1];
                for (int j = 1; j <= 9; j++) m /= fact[cnt[j]];
                cnt[d]++;
                upper += m;
            }
            if (upper <= best) process = false;
            else if (upper > 5000) {
                double dens = 3.75 / (((double)L - 0.5) * 2.302585092994046);
                double e = (double)upper * dens;
                double lim = 1.2 * e;
                double b = (double)best;
                if (b > lim && (b - lim) * (b - lim) > 16.0 * e) process = false;
            }
        }
        if (process) {
            uint64_t c = (L > 1 && sum % 3 == 0) ? 0 : A046811_count(cnt, L);
            if (!have_best || c > best) {
                have_best = true;
                best = c;
                uint64_t v = 0;
                for (int i = 0; i < L; i++) v = v * 10 + (uint64_t)dig[i];
                cache[ncache++] = v;
            }
        }
        /* advance to next nondecreasing digit sequence */
        int p = L - 1;
        while (p >= 0 && dig[p] == 9) p--;
        if (p < 0) {
            L++;
            for (int i = 0; i < L && i < 20; i++) dig[i] = 1;
        } else {
            int v = dig[p] + 1;
            for (int i = p; i < L; i++) dig[i] = v;
        }
    }
    if (n > ncache) return 0;
    return (seq_t)cache[n - 1];
}
