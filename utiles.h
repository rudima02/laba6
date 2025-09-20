#pragma once

#include <cstdint>
#include <vector>

void randKey(uint8_t(&key)[16]);


std::vector<uint8_t> encryptCBC(
    const std::vector<uint8_t>& data,
    uint8_t* roundKeys,
    uint8_t iv[4][4]
);


std::vector<uint8_t> decryptCBC(
    const std::vector<uint8_t>& data,
    uint8_t* roundKeys,
    uint8_t iv[4][4]
);
