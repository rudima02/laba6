#include "aes.h"
#include "tables.h"
#include <cstring>
#include <cstdint>


const int Nr = 10;
const int Nk = 4;
const int block_size = 16;

uint8_t iv[4][4] = {
       {0x00,0x01,0x02,0x03},
       {0x04,0x05,0x06,0x07},
       {0x08,0x09,0x0A,0x0B},
       {0x0C,0x0D,0x0E,0x0F}
};

static uint8_t xtime(uint8_t x) {
    return (uint8_t)((x << 1) ^ ((x & 0x80) ? 0x1B : 0x00));
}

static uint8_t mul(uint8_t x, uint8_t factor) {
    switch (factor) {
    case 0x01: return x;
    case 0x02: return xtime(x);
    case 0x03: return (uint8_t)(xtime(x) ^ x);
    default: return 0;
    }
}

static uint8_t mulInv(uint8_t x, uint8_t factor) {
    switch (factor) {
    case 0x09:
        return (uint8_t)(xtime(xtime(xtime(x))) ^ x);
    case 0x0b:
        return (uint8_t)(xtime(xtime(xtime(x)) ^ x) ^ x);
    case 0x0d:
        return (uint8_t)(xtime(xtime(xtime(x) ^ x)) ^ x);
    case 0x0e:
        return (uint8_t)(xtime(xtime(xtime(x) ^ x) ^ x));
    default:
        return 0;
    }
}


static void subBytes(uint8_t(&state)[4][4]) {
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            state[i][j] = s_box[state[i][j]];
}

static void InvSubBytes(uint8_t(&state)[4][4]) {
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            state[i][j] = inv_s_box[state[i][j]];
}

static void ShiftsRows(uint8_t(&state)[4][4]) {
    uint8_t temp;
    // строка 1 налево на 1
    temp = state[1][0];
    state[1][0] = state[1][1];
    state[1][1] = state[1][2];
    state[1][2] = state[1][3];
    state[1][3] = temp;
    // строка 2 налево на 2
    temp = state[2][0];
    uint8_t temp2 = state[2][1];
    state[2][0] = state[2][2];
    state[2][1] = state[2][3];
    state[2][2] = temp;
    state[2][3] = temp2;
    // строка 3 налево на 3 направо на 1
    temp = state[3][3];
    state[3][3] = state[3][2];
    state[3][2] = state[3][1];
    state[3][1] = state[3][0];
    state[3][0] = temp;
}

static void InvShiftRows(uint8_t(&state)[4][4]) {
    uint8_t temp;
    // строка 1 направо на 1
    temp = state[1][3];
    state[1][3] = state[1][2];
    state[1][2] = state[1][1];
    state[1][1] = state[1][0];
    state[1][0] = temp;
    //строка 2 направо на 2
    temp = state[2][0];
    uint8_t temp2 = state[2][1];
    state[2][0] = state[2][2];
    state[2][1] = state[2][3];
    state[2][2] = temp;
    state[2][3] = temp2;
    //строка 3 направо на 3 налево на 1
    temp = state[3][0];
    state[3][0] = state[3][1];
    state[3][1] = state[3][2];
    state[3][2] = state[3][3];
    state[3][3] = temp;
}

static void mixColumns(uint8_t(&state)[4][4]) {
    uint8_t temp[4];
    for (int i = 0; i < 4; ++i) {
        temp[0] = (uint8_t)(mul(state[0][i], 0x02) ^ mul(state[1][i], 0x03) ^ state[2][i] ^ state[3][i]);
        temp[1] = (uint8_t)(state[0][i] ^ mul(state[1][i], 0x02) ^ mul(state[2][i], 0x03) ^ state[3][i]);
        temp[2] = (uint8_t)(state[0][i] ^ state[1][i] ^ mul(state[2][i], 0x02) ^ mul(state[3][i], 0x03));
        temp[3] = (uint8_t)(mul(state[0][i], 0x03) ^ state[1][i] ^ state[2][i] ^ mul(state[3][i], 0x02));
        for (int j = 0; j < 4; ++j) state[j][i] = temp[j];
    }
}

static void InvMixColumns(uint8_t(&state)[4][4]) {
    uint8_t temp[4];
    for (int i = 0; i < 4; ++i) {
        temp[0] = (uint8_t)(mulInv(state[0][i], 0x0e) ^ mulInv(state[1][i], 0x0b) ^ mulInv(state[2][i], 0x0d) ^ mulInv(state[3][i], 0x09));
        temp[1] = (uint8_t)(mulInv(state[0][i], 0x09) ^ mulInv(state[1][i], 0x0e) ^ mulInv(state[2][i], 0x0b) ^ mulInv(state[3][i], 0x0d));
        temp[2] = (uint8_t)(mulInv(state[0][i], 0x0d) ^ mulInv(state[1][i], 0x09) ^ mulInv(state[2][i], 0x0e) ^ mulInv(state[3][i], 0x0b));
        temp[3] = (uint8_t)(mulInv(state[0][i], 0x0b) ^ mulInv(state[1][i], 0x0d) ^ mulInv(state[2][i], 0x09) ^ mulInv(state[3][i], 0x0e));
        for (int j = 0; j < 4; ++j) state[j][i] = temp[j];
    }
}

static void addRoundKey(uint8_t(&state)[4][4], const uint8_t* key) {
    for (int col = 0; col < 4; ++col)
        for (int row = 0; row < 4; ++row)
            state[row][col] ^= key[col * 4 + row];
}


void keyExpansion(const uint8_t* key, uint8_t* expandedKey) {
    int i = 0;
    // начальные 16 байт
    while (i < Nk * 4) {
        expandedKey[i] = key[i];
        ++i;
    }
    i = Nk;
    while (i < 4 * (Nr + 1)) {
        uint8_t tempWord[4];
        for (int j = 0; j < 4; ++j)
            tempWord[j] = expandedKey[4 * (i - 1) + j];

        if (i % Nk == 0) {
            
            uint8_t t = tempWord[0];
            tempWord[0] = tempWord[1];
            tempWord[1] = tempWord[2];
            tempWord[2] = tempWord[3];
            tempWord[3] = t;

            for (int j = 0; j < 4; ++j) tempWord[j] = s_box[tempWord[j]];

            tempWord[0] ^= rcon[i / Nk];
        }

        for (int j = 0; j < 4; ++j)
            expandedKey[4 * i + j] = expandedKey[4 * (i - Nk) + j] ^ tempWord[j];

        ++i;
    }
}


void encryptBlock(uint8_t(&state)[4][4], const uint8_t* roundKeys) {
    addRoundKey(state, roundKeys);

    for (int round = 1; round < Nr; ++round) {
        subBytes(state);
        ShiftsRows(state);
        mixColumns(state);
        addRoundKey(state, roundKeys + round * 16);
    }

    // последний раунд
    subBytes(state);
    ShiftsRows(state);
    addRoundKey(state, roundKeys + Nr * 16);
}

void decryptBlock(uint8_t(&state)[4][4], const uint8_t* roundKeys) {
    addRoundKey(state, roundKeys + Nr * 16);

    for (int round = Nr - 1; round >= 1; --round) {
        InvShiftRows(state);
        InvSubBytes(state);
        addRoundKey(state, roundKeys + round * 16);
        InvMixColumns(state);
    }

    InvShiftRows(state);
    InvSubBytes(state);
    addRoundKey(state, roundKeys);
}

