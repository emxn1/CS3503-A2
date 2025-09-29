// CS 3503 - Assignment 2
// Direct mappings + signed representations
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <ctype.h>

static void to_32bit_binary(uint32_t v, char *out) {
    for (int i = 31; i >= 0; --i) out[31 - i] = ((v >> i) & 1U) ? '1' : '0';
    out[32] = '\0';
}
static void map3(int d, char *out) {
    out[0] = (d & 4) ? '1' : '0';
    out[1] = (d & 2) ? '1' : '0';
    out[2] = (d & 1) ? '1' : '0';
}

void oct_to_bin(const char *oct, char *out) {
    size_t n = strlen(oct);
    size_t k = 0;
    for (size_t i = 0; i < n; ++i) {
        int d = oct[i] - '0';
        char tmp[3];
        map3(d, tmp);
        out[k++] = tmp[0];
        out[k++] = tmp[1];
        out[k++] = tmp[2];
    }
    out[k] = '\0';
}

void hex_to_bin(const char *hex, char *out) {
    size_t n = strlen(hex), k = 0;
    for (size_t i = 0; i < n; ++i) {
        unsigned c = (unsigned)hex[i];
        unsigned v;
        if (c >= '0' && c <= '9') v = c - '0';
        else if (c >= 'A' && c <= 'F') v = 10 + (c - 'A');
        else if (c >= 'a' && c <= 'f') v = 10 + (c - 'a');
        else v = 0;
        out[k++] = (v & 8) ? '1' : '0';
        out[k++] = (v & 4) ? '1' : '0';
        out[k++] = (v & 2) ? '1' : '0';
        out[k++] = (v & 1) ? '1' : '0';
    }
    out[k] = '\0';
}

void oct_to_hex(const char *oct, char *out) {
    char bin[512];
    oct_to_bin(oct, bin);

    size_t blen = strlen(bin);
    size_t pad = (4 - (blen % 4)) % 4;
    char padded[520];
    for (size_t i = 0; i < pad; ++i) padded[i] = '0';
    memcpy(padded + pad, bin, blen + 1);

    static const char *map = "0123456789ABCDEF";
    size_t plen = blen + pad;
    size_t k = 0;
    for (size_t i = 0; i < plen; i += 4) {
        unsigned v = (padded[i]   - '0') << 3 |
                     (padded[i+1] - '0') << 2 |
                     (padded[i+2] - '0') << 1 |
                     (padded[i+3] - '0');
        out[k++] = map[v];
    }
    out[k] = '\0';

    size_t i = 0;
    while (out[i] == '0' && out[i+1] != '\0') ++i;
    if (i) memmove(out, out + i, k - i + 1);
}

void to_sign_magnitude(int32_t n, char *out) {
    if (n >= 0) {
        to_32bit_binary((uint32_t)n, out);
    } else {
        uint32_t mag = (uint32_t)(-(int64_t)n);
        char magbits[33];
        to_32bit_binary(mag, magbits);
        out[0] = '1';
        memcpy(out + 1, magbits + 1, 31);
        out[32] = '\0';
    }
}

void to_ones_complement(int32_t n, char *out) {
    if (n >= 0) {
        to_32bit_binary((uint32_t)n, out);
    } else {
        uint32_t mag = (uint32_t)(-(int64_t)n);
        char tmp[33];
        to_32bit_binary(mag, tmp);
        for (int i = 0; i < 32; ++i) out[i] = (tmp[i] == '0') ? '1' : '0';
        out[32] = '\0';
    }
}

void to_twos_complement(int32_t n, char *out) {
    to_32bit_binary((uint32_t)n, out);
}
