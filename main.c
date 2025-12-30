// clang main.c definitions.c lengths.c words.c wordtypes.c

#include <ctype.h>
#include <stdio.h>
#include <string.h>

#define WORD_COUNT 176023

typedef char const* c_string;
typedef __UINT64_TYPE__ u64;
typedef __UINT8_TYPE__ u8;

extern const u8 lengths[WORD_COUNT];
extern const c_string words[WORD_COUNT];
extern const c_string definitions[WORD_COUNT];
extern const c_string wordtypes[WORD_COUNT];

int main(int argc, char* argv[])
{
    if (argc < 2) {
        fprintf(stderr, "USAGE: %s <word>\n", argv[0]);
        return 1;
    }

    char* word = argv[1];
    u64 length = strlen(word);
    if (length >= 256) {
        fprintf(stderr, "word very long\n");
        return 1;
    }
    u8 trunc = length;
    for (u8 i = 0; i < trunc; i++) word[i] = tolower(word[i]);

    int match = 0;
    for (int i = 0; i < WORD_COUNT; i++) {
        if (lengths[i] != trunc) {
            if (match) break;
            continue;
        }
        if (*word != *words[i]) {
            if (match) break;
            continue;
        }
        if (memcmp(word + 1, words[i] + 1, length - 1) != 0) {
            if (match) break;
            continue;
        }
        match++;
        printf("\n%*d %s%s %s\n   %s\n", match < 10 ? 2 : 0, match, words[i], wordtypes[i][0] != '\0' ? " -" : "", wordtypes[i], definitions[i]);
    }
    if (!match) {
        fprintf(stderr, "word does not exist\n");
        return 1;
    }

    printf("\n");
    return 0;
}
