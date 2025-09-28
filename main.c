
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

// Prototypes implemented in convert.c
void oct_to_bin(const char *oct, char *out);
void oct_to_hex(const char *oct, char *out);
void hex_to_bin(const char *hex, char *out);
void to_sign_magnitude(int32_t n, char *out);
void to_ones_complement(int32_t n, char *out);
void to_twos_complement(int32_t n, char *out);

static void trim(char *s) {
    size_t n = strlen(s);
    while (n && (s[n-1]=='\n' || s[n-1]=='\r')) s[--n]=0;
}

int main(int argc, char **argv) {
    const char *path = (argc >= 2) ? argv[1] : "A2_tests.txt";
    FILE *f = fopen(path, "r");
    if (!f) { fprintf(stderr, "Error: Could not open %s\n", path); return 1; }

    char line[512], func[64], in1[256], expected[512], actual[512];
    unsigned total=0, passed=0, id=0;

    while (fgets(line, sizeof(line), f)) {
        trim(line);
        if (!line[0] || line[0]=='#') continue;
        int tok = sscanf(line, "%63s %255s %511s", func, in1, expected);
        if (tok < 3) continue;

        actual[0] = 0; id++; total++;
        if (!strcmp(func,"oct_to_bin")) {
            oct_to_bin(in1, actual);
        } else if (!strcmp(func,"oct_to_hex")) {
            oct_to_hex(in1, actual);
        } else if (!strcmp(func,"hex_to_bin")) {
            hex_to_bin(in1, actual);
        } else if (!strcmp(func,"to_sign_magnitude")) {
            int32_t n = (int32_t)strtol(in1, NULL, 10);
            to_sign_magnitude(n, actual);
        } else if (!strcmp(func,"to_ones_complement")) {
            int32_t n = (int32_t)strtol(in1, NULL, 10);
            to_ones_complement(n, actual);
        } else if (!strcmp(func,"to_twos_complement")) {
            int32_t n = (int32_t)strtol(in1, NULL, 10);
            to_twos_complement(n, actual);
        } else {
            total--; id--; continue;
        }

        int ok = strcmp(actual, expected)==0;
        if (ok) passed++;
        printf("Test %u: %s(%s) -> Expected: \"%s\", Got: \"%s\" [%s]\n",
               id, func, in1, expected, actual, ok ? "PASS" : "FAIL");
    }
    fclose(f);
    printf("Summary: %u/%u tests passed\n", passed, total);
    return (passed==total)?0:2;
}
