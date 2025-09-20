#include <cstdint>
#include <vector>

extern const int Nr;
extern const int Nk;
extern const int block_size;

void keyExpansion(const uint8_t* key, uint8_t* expandedKey);
void encryptBlock(uint8_t(&state)[4][4], const uint8_t* roundKeys);
void decryptBlock(uint8_t(&state)[4][4], const uint8_t* roundKeys);


std::vector<uint8_t> encryptCBC(const std::vector<uint8_t>& data, uint8_t* roundKeys, uint8_t iv[4][4]);
std::vector<uint8_t> decryptCBC(const std::vector<uint8_t>& data, uint8_t* roundKeys, uint8_t iv[4][4]);

void randKey(uint8_t(&key)[16]);

int task2();
