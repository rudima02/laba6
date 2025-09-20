#include "aes.h"
#include <random>
#include <vector>
#include <cstdint>
#include <cstring>
#include <iterator>

void randKey(uint8_t(&key)[16]) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(0, 255);
    for (int i = 0; i < 16; ++i) key[i] = static_cast<uint8_t>(dist(gen));
}

static void addPadding(std::vector<uint8_t>& data) {
    size_t paddingSize = block_size - (data.size() % block_size);
    if (paddingSize == 0) paddingSize = block_size;
    for (size_t i = 0; i < paddingSize; ++i) data.emplace_back(static_cast<uint8_t>(paddingSize));
}

static void removePadding(std::vector<uint8_t>& data) {
    if (data.empty()) return;
    uint8_t paddingSize = data.back();
    if (paddingSize == 0 || paddingSize > block_size || paddingSize > data.size()) return;
    for (size_t i = 0; i < paddingSize; ++i)
        if (data[data.size() - 1 - i] != paddingSize) return;
    data.resize(data.size() - paddingSize);
}

std::vector<uint8_t> encryptCBC(const std::vector<uint8_t>& data, uint8_t* roundKeys, uint8_t iv[4][4]) {
    std::vector<uint8_t> result;
    std::vector<uint8_t> input = data;
    addPadding(input);

    uint8_t prevBlock[16];
    std::memcpy(prevBlock, iv, 16);

    for (size_t i = 0; i < input.size(); i += 16) {
        uint8_t block[16];
        std::memcpy(block, &input[i], 16);
        for (int j = 0; j < 16; ++j) block[j] ^= prevBlock[j];

        uint8_t state[4][4];
        for (int k = 0; k < 16; ++k) state[k % 4][k / 4] = block[k];

        encryptBlock(state, roundKeys);

        for (int k = 0; k < 16; ++k) {
            uint8_t val = state[k % 4][k / 4];
            result.emplace_back(val);
            prevBlock[k] = val;
        }
    }

    return result;
}

std::vector<uint8_t> decryptCBC(const std::vector<uint8_t>& data, uint8_t* roundKeys, uint8_t iv[4][4]) {
    std::vector<uint8_t> result;
    uint8_t prevBlock[16];
    std::memcpy(prevBlock, iv, 16);

    for (size_t i = 0; i < data.size(); i += 16) {
        uint8_t block[16];
        std::memcpy(block, &data[i], 16);

        uint8_t state[4][4];
        for (int k = 0; k < 16; ++k) state[k % 4][k / 4] = block[k];

        decryptBlock(state, roundKeys);

        for (int k = 0; k < 16; ++k) {
            uint8_t val = (uint8_t)(state[k % 4][k / 4] ^ prevBlock[k]);
            result.emplace_back(val);
        }

        std::memcpy(prevBlock, block, 16);
    }

    removePadding(result);
    return result;
}
