#include <cstdio> // printf()
#include <cstring> // strlen()

#include "base64.h"

int main() {
    const char *in = "This is a Arduino Sketch. The selected board is a Esp32-H2. The consumption is 14.8mA powered with 5V USB.";
    size_t inLen = strlen(in);
    printf("in length: %llu\n", inLen);

    int len = base64_get_encoded_length(inLen);
    printf("out length: %ld\n", len);

    char *out = new char[len];
    base64_encode((char*)in, inLen, out);
    printf("encoded: %s\n", out);

    return 0;
}