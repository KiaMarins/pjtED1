#ifndef SHA256_H
#define SHA256_H

#include <stddef.h>
#include <stdint.h>

#define SHA256_DIGEST_LENGTH 32

void SHA256(const unsigned char *data, size_t len, unsigned char *hash);

#endif

