/*
 * A097601  Differences between A045918 and A047842.
 * https://oeis.org/A097601
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, sign, base
 * Formula:   a(n) = A045918(n) - A047842(n)
 * Range:     i8 n <= 19, i16 n <= 100, i32 n <= 10000, i64 n <= 10000,
 *            i128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>

static seq_t A045918_a(idx_t n)
{
    unsigned char digits[20];
    size_t len = 0;
    uint64_t tmp = (uint64_t)n;
    do {
        digits[len++] = (unsigned char)(tmp % 10);
        tmp /= 10;
    } while (tmp > 0);

    seq_t res = (seq_t)0;

    for (int i = (int)len - 1; i >= 0; ) {
        unsigned char cur = digits[i];
        size_t cnt = 1;
        while (i - 1 >= 0 && digits[i - 1] == cur) {
            ++cnt;
            --i;
        }
        unsigned char cnt_digits[20];
        size_t cnt_len = 0;
        size_t ctmp = cnt;
        do {
            cnt_digits[cnt_len++] = (unsigned char)(ctmp % 10);
            ctmp /= 10;
        } while (ctmp > 0);
        for (long long j = (long long)cnt_len - 1; j >= 0; --j) {
            res = res * (seq_t)10 + (seq_t)cnt_digits[j];
        }
        res = res * (seq_t)10 + (seq_t)cur;
        --i;
    }
    return res;
}

static seq_t A047842_a(idx_t n)
{
    unsigned int cnt[10] = {0};
    idx_t t = n;
    if (t == 0)
        cnt[0] = 1;
    else
        while (t > 0) {
            cnt[t % 10]++;
            t /= 10;
        }

    seq_t result = 0;
    for (int d = 0; d < 10; ++d) {
        unsigned int c = cnt[d];
        if (c == 0)
            continue;
        int digits_c = (c < 10) ? 1 : (c < 100 ? 2 : 3);
        seq_t mult = 1;
        for (int i = 0; i < digits_c + 1; ++i)
            mult *= (seq_t)10;
        seq_t part = ((seq_t)c) * 10 + (seq_t)d;
        result = result * mult + part;
    }
    return result;
}

seq_t a(idx_t n)
{
    return A045918_a(n) - A047842_a(n);
}
