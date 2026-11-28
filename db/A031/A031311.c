/*
 * A031311  a(n)=least k such that base 10 representation of n begins at s(k),
 *          where s=A031310.
 * https://oeis.org/A031311
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that the decimal digits of n begin at s(k),
 *            s = A031310 (digit-complement of Champernowne's string).
 *            Computed by finding the first occurrence of the complemented
 *            digits of n in 123456789101112...; candidate numbers are derived
 *            by length and offset, then verified
 * Range:     u8 n <= 16, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 60 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A031311_p10(int e) {
    seq_t r = 1;
    while (e-- > 0) r *= 10;
    return r;
}

static seq_t A031311_val(const int *p, int from, int cnt) {
    seq_t v = 0;
    for (int i = 0; i < cnt; i++) v = v * 10 + p[from + i];
    return v;
}

static bool A031311_verify(seq_t x, int j, const int *p, int L) {
    int buf[96];
    int len = 0;
    seq_t t = x;
    while (t > 0) { buf[len++] = (int)(long long)(t % 10); t /= 10; }
    int pos = j;
    for (int i = 0; i < L; i++) {
        if (pos >= len) {
            x++;
            len = 0;
            t = x;
            while (t > 0) { buf[len++] = (int)(long long)(t % 10); t /= 10; }
            pos = 0;
        }
        if (buf[len - 1 - pos] != p[i]) return false;
        pos++;
    }
    return true;
}

static void A031311_consider(seq_t x, int d, int j, seq_t start, const int *p, int L,
                             seq_t *best, bool *have) {
    seq_t lo = A031311_p10(d - 1);
    if (x < lo) return;
    if (x >= lo * 10) return;
    if (!A031311_verify(x, j, p, L)) return;
    seq_t pos = start + (x - lo) * d + j;
    if (!*have || pos < *best) { *best = pos; *have = true; }
}

seq_t a(idx_t n)
{
    int p[64];
    int L = 0;
    {
        int tmp[64];
        idx_t m = n;
        while (m > 0) { tmp[L++] = (int)(m % 10); m /= 10; }
        for (int i = 0; i < L; i++) p[i] = 9 - tmp[L - 1 - i];
    }
    seq_t best = 0;
    bool have = false;
    seq_t start = 1;
    for (int d = 1; d <= L + 1; d++) {
        for (int j = 0; j < d; j++) {
            /* all-nines number carrying into d+1 digits */
            A031311_consider(A031311_p10(d) - 1, d, j, start, p, L, &best, &have);
            if (L <= d - j) {
                seq_t P = A031311_val(p, 0, L);
                seq_t x;
                if (j == 0) x = P * A031311_p10(d - L);
                else x = A031311_p10(d - 1) + P * A031311_p10(d - j - L);
                A031311_consider(x, d, j, start, p, L, &best, &have);
            } else {
                int t = d - j;
                int r = L - t;
                int rp = r < d ? r : d;
                seq_t S = A031311_val(p, 0, t);
                seq_t Rp = A031311_val(p, t, rp);
                int mm = t < (d - rp) ? t : (d - rp);
                seq_t w = (S + 1) % A031311_p10(mm);
                seq_t y = Rp * A031311_p10(d - rp) + w;
                if (y > 0) A031311_consider(y - 1, d, j, start, p, L, &best, &have);
            }
        }
        start += (seq_t)9 * A031311_p10(d - 1) * d;
    }
    return best;
}
