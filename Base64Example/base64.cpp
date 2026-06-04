#include "base64.h"

#include <cstdio>

static const char b64_table[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
static const char b64_url_table[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_";

static int get_b64_val(char c, bool is_url) {
    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= 'a' && c <= 'z') return c - 'a' + 26;
    if (c >= '0' && c <= '9') return c - '0' + 52;
    if (!is_url) {
        if (c == '+') return 62;
        if (c == '/') return 63;
    } else {
        if (c == '-') return 62;
        if (c == '_') return 63;
    }
    return -1;
}

int base64_get_encoded_length(int dataLength) {
    return 4 * ((dataLength + 2) / 3) + 1;
}

int base64_get_decoded_length(int dataLength) {
    return (dataLength * 3) / 4;
}

static void encode_core(char *dataIn, int dataLength, char *dataOut, const char *table) {
    int i = 0, j = 0;
    int index = 0;
    int max = base64_get_encoded_length(dataLength);
    printf("max: %d\n", max);
    unsigned char char_array_3[3];
    unsigned char char_array_4[4];

    while (dataLength--) {
        char_array_3[i++] = *(dataIn++);

        if (i == 3) {
            char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
            char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
            char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);
            char_array_4[3] = char_array_3[2] & 0x3f;

            for (i = 0; i < 4; i++) {
                dataOut[index++] = table[char_array_4[i]];
                if (index == max) {
                    dataOut[index - 1] = '\0';
                    printf("1 - index: %d\n", index);
                    return;
                }
            }
            i = 0;
        }
    }

    if (i) {
        for (j = i; j < 3; j++) {
            char_array_3[j] = '\0';
        }

        char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
        char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
        char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);
        char_array_4[3] = char_array_3[2] & 0x3f;

        for (j = 0; j < i + 1; j++) {
            dataOut[index++] = table[char_array_4[j]];
            if (index == max) {
                dataOut[index - 1] = '\0';
                printf("2 - index: %d\n", index);
                return;
            }
        }

        while ((i++ < 3)) {
            dataOut[index++] = '=';
            if (index == max) {
                dataOut[index - 1] = '\0';
                printf("3 - index: %d\n", index);
                return;
            }
        }
    }
    dataOut[index - 1] = '\0';
    printf("4 - index: %d\n", index);
}

static void decode_core(char *dataIn, int dataLength, char *dataOut, bool is_url) {
    int in_idx = 0;
    int i = 0, j = 0;
    unsigned char char_array_4[4];
    unsigned char char_array_3[3];

    while (dataLength-- && dataIn[in_idx] != '=') {
        char c = dataIn[in_idx++];
        if (get_b64_val(c, is_url) == -1) continue;

        char_array_4[i++] = c;
        if (i == 4) {
            for (i = 0; i < 4; i++) {
                char_array_4[i] = get_b64_val(char_array_4[i], is_url);
            }

            char_array_3[0] = (char_array_4[0] << 2) + ((char_array_4[1] & 0x30) >> 4);
            char_array_3[1] = ((char_array_4[1] & 0xf) << 4) + ((char_array_4[2] & 0x3c) >> 2);
            char_array_3[2] = ((char_array_4[2] & 0x3) << 6) + char_array_4[3];

            for (i = 0; i < 3; i++) {
                *(dataOut++) = char_array_3[i];
            }
            i = 0;
        }
    }
    if (i) {
        for (j = i; j < 4; j++) {
            char_array_4[j] = 0;
        }

        for (j = 0; j < 4; j++) {
            char_array_4[j] = get_b64_val(char_array_4[j], is_url);
        }

        char_array_3[0] = (char_array_4[0] << 2) + ((char_array_4[1] & 0x30) >> 4);
        char_array_3[1] = ((char_array_4[1] & 0xf) << 4) + ((char_array_4[2] & 0x3c) >> 2);
        char_array_3[2] = ((char_array_4[2] & 0x3) << 6) + char_array_4[3];

        for (j = 0; j < i - 1; j++) {
            *(dataOut++) = char_array_3[j];
        }
    }
}

void base64_encode(char *dataIn, int dataLength, char *dataOut) {
    encode_core(dataIn, dataLength, dataOut, b64_table);
}

void base64_decode(char *dataIn, int dataLength, char *dataOut) {
    decode_core(dataIn, dataLength, dataOut, false);
}

void base64_encode_url(char *dataIn, int dataLength, char *dataOut) {
    encode_core(dataIn, dataLength, dataOut, b64_url_table);
}

void base64_decode_url(char *dataIn, int dataLength, char *dataOut) {
    decode_core(dataIn, dataLength, dataOut, true);
}
