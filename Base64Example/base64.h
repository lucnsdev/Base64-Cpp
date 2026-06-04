#ifndef BASE64_H
#define BASE64_H

int base64_get_encoded_length(int dataLength);
int base64_get_decoded_length(int dataLength);
void base64_encode(char *dataIn, int dataLength, char *dataOut);
void base64_decode(char *dataIn, int dataLength, char *dataOut);
void base64_encode_url(char *dataIn, int dataLength, char *dataOut);
void base64_decode_url(char *dataIn, int dataLength, char *dataOut);

#endif
