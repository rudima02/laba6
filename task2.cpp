#include "aes.h"
#include "utiles.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <iterator>
#include <cstdint>
#include <cstring>

int task2() {
    setlocale(LC_ALL, "Russian"); 
    const std::string inputFilename = "input.txt";
    const std::string encryptedFilename = "encrypted.bin";
    const std::string decryptedFilename = "decrypted.txt";

    std::ifstream inputFile(inputFilename, std::ios::binary);
    if (!inputFile) {
        std::cerr << "Ошибка открытия входного файла: " << inputFilename << std::endl;
        return 1;
    }
    inputFile.seekg(0, std::ios::end);
    std::streamsize fileSize = inputFile.tellg();
    inputFile.seekg(0, std::ios::beg);

    std::vector<uint8_t> inputData;
    if (fileSize > 0) {
        inputData.resize((size_t)fileSize);
        inputFile.read(reinterpret_cast<char*>(inputData.data()), fileSize);
    }
    inputFile.close();

    uint8_t key[16];
    randKey(key);
    uint8_t roundKeys[176];
    keyExpansion(key, roundKeys);

 
    uint8_t iv[4][4] = {
        {0x00,0x01,0x02,0x03},
        {0x04,0x05,0x06,0x07},
        {0x08,0x09,0x0A,0x0B},
        {0x0C,0x0D,0x0E,0x0F}
    };

    std::vector<uint8_t> encrypted = encryptCBC(inputData, roundKeys, iv);

    // ключ,а затем данные
    std::ofstream outEnc(encryptedFilename, std::ios::binary);
    if (!outEnc) {
        std::cerr << "Ошибка создания файла: " << encryptedFilename << std::endl;
        return 1;
    }
    outEnc.write(reinterpret_cast<char*>(key), 16);
    if (!encrypted.empty()) outEnc.write(reinterpret_cast<char*>(encrypted.data()), encrypted.size());
    outEnc.close();

    std::cout << "Зашифровано в " << encryptedFilename << std::endl;

    std::ifstream inEnc(encryptedFilename, std::ios::binary);
    if (!inEnc) {
        std::cerr << "Ошибка открытия файла " << encryptedFilename << std::endl;
        return 1;
    }

    uint8_t fileKey[16];
    inEnc.read(reinterpret_cast<char*>(fileKey), 16);
    std::vector<uint8_t> encData((std::istreambuf_iterator<char>(inEnc)), std::istreambuf_iterator<char>());
    inEnc.close();

    uint8_t fileRoundKeys[176];
    keyExpansion(fileKey, fileRoundKeys);

    std::vector<uint8_t> decrypted = decryptCBC(encData, fileRoundKeys, iv);

    std::ofstream outDec(decryptedFilename, std::ios::binary);
    if (!outDec) {
        std::cerr << "Ошибка создания файла: " << decryptedFilename << std::endl;
        return 1;
    }
    if (!decrypted.empty()) outDec.write(reinterpret_cast<char*>(decrypted.data()), decrypted.size());
    outDec.close();

    std::cout << "Дешифровано в " << decryptedFilename << std::endl;

    return 0;
}
