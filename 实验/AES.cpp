#include <iostream>
using namespace std;

// 定义S盒
int S_box[16][16] = {
    {0x63, 0x7C, 0x77, 0x7B, 0xF2, 0x6B, 0x6F, 0xC5, 0x30, 0x01, 0x67, 0x2B, 0xFE, 0xD7, 0xAB, 0x76},
    {0xCA, 0x82, 0xC9, 0x7D, 0xFA, 0x59, 0x47, 0xF0, 0xAD, 0xD4, 0xA2, 0xAF, 0x9C, 0xA4, 0x72, 0xC0},
    {0xB7, 0xFD, 0x93, 0x26, 0x36, 0x3F, 0xF7, 0xCC, 0x34, 0xA5, 0xE5, 0xF1, 0x71, 0xD8, 0x31, 0x15},
    {0x04, 0xC7, 0x23, 0xC3, 0x18, 0x96, 0x05, 0x9A, 0x07, 0x12, 0x80, 0xE2, 0xEB, 0x27, 0xB2, 0x75},
    {0x09, 0x83, 0x2C, 0x1A, 0x1B, 0x6E, 0x5A, 0xA0, 0x52, 0x3B, 0xD6, 0xB3, 0x29, 0xE3, 0x2F, 0x84},
    {0x53, 0xD1, 0x00, 0xED, 0x20, 0xFC, 0xB1, 0x5B, 0x6A, 0xCB, 0xBE, 0x39, 0x4A, 0x4C, 0x58, 0xCF},
    {0xD0, 0xEF, 0xAA, 0xFB, 0x43, 0x4D, 0x33, 0x85, 0x45, 0xF9, 0x02, 0x7F, 0x50, 0x3C, 0x9F, 0xA8},
    {0x51, 0xA3, 0x40, 0x8F, 0x92, 0x9D, 0x38, 0xF5, 0xBC, 0xB6, 0xDA, 0x21, 0x10, 0xFF, 0xF3, 0xD2},
    {0xCD, 0x0C, 0x13, 0xEC, 0x5F, 0x97, 0x44, 0x17, 0xC4, 0xA7, 0x7E, 0x3D, 0x64, 0x5D, 0x19, 0x73},
    {0x60, 0x81, 0x4F, 0xDC, 0x22, 0x2A, 0x90, 0x88, 0x46, 0xEE, 0xB8, 0x14, 0xDE, 0x5E, 0x0B, 0xDB},
    {0xE0, 0x32, 0x3A, 0x0A, 0x49, 0x06, 0x24, 0x5C, 0xC2, 0xD3, 0xAC, 0x62, 0x91, 0x95, 0xE4, 0x79},
    {0xE7, 0xC8, 0x37, 0x6D, 0x8D, 0xD5, 0x4E, 0xA9, 0x6C, 0x56, 0xF4, 0xEA, 0x65, 0x7A, 0xAE, 0x08},
    {0xBA, 0x78, 0x25, 0x2E, 0x1C, 0xA6, 0xB4, 0xC6, 0xE8, 0xDD, 0x74, 0x1F, 0x4B, 0xBD, 0x8B, 0x8A},
    {0x70, 0x3E, 0xB5, 0x66, 0x48, 0x03, 0xF6, 0x0E, 0x61, 0x35, 0x57, 0xB9, 0x86, 0xC1, 0x1D, 0x9E},
    {0xE1, 0xF8, 0x98, 0x11, 0x69, 0xD9, 0x8E, 0x94, 0x9B, 0x1E, 0x87, 0xE9, 0xCE, 0x55, 0x28, 0xDF},
    {0x8C, 0xA1, 0x89, 0x0D, 0xBF, 0xE6, 0x42, 0x68, 0x41, 0x99, 0x2D, 0x0F, 0xB0, 0x54, 0xBB, 0x16}
};

// 将一位十六进制字符转换成十进制整数
int hex1ToDec(char hexchar) {
    if (hexchar >= '0' && hexchar <= '9') {
        return (int)hexchar - '0';
    }
    if (hexchar >= 'A' && hexchar <= 'Z') {
        return (int)hexchar - 'A' + 10;
    }
    if (hexchar >= 'a' && hexchar <= 'z') {
        return (int)hexchar - 'a' + 10;
    }
    return -1;
}

// 将两位的十六进制整数转换成char[]类型的字符串
void intToHexString(int value, char* buffer) {
    // 确保只取低8位（两位十六进制）
    unsigned char byte = static_cast<unsigned char>(value);

    // 提取高4位和低4位
    int high = (byte >> 4) & 0x0F; // 高4位
    int low = byte & 0x0F; // 低4位

    // 转换为字符
    buffer[0] = (high < 10) ? ('0' + high) : ('A' + high - 10); // 高位字符
    buffer[1] = (low < 10) ? ('0' + low) : ('A' + low - 10); // 低位字符
    buffer[2] = '\0';
}

// 求两个十六进制数（字符串类型）的异或（结果中若有字母均为大写）
void xor_string(char* p1, char* p2, int n, char* result) {
    // 结果储存在result中
    
    for (int i = 0; i < n; i++) {
        // 转换p1[i]为对应的数值
        int v1;
        if (p1[i] >= '0' && p1[i] <= '9') {
            v1 = p1[i] - '0';
        }
        else if (p1[i] >= 'A' && p1[i] <= 'F') {
            v1 = 10 + (p1[i] - 'A');
        }
        else if (p1[i] >= 'a' && p1[i] <= 'f') {
            v1 = 10 + (p1[i] - 'a');
        }
        else {
            v1 = 0; // 输入不合法（假设输入合法，此情况不会发生）
        }

        // 转换p2[i]为对应的数值
        int v2;
        if (p2[i] >= '0' && p2[i] <= '9') {
            v2 = p2[i] - '0';
        }
        else if (p2[i] >= 'A' && p2[i] <= 'F') {
            v2 = 10 + (p2[i] - 'A');
        }
        else if (p2[i] >= 'a' && p2[i] <= 'f') {
            v2 = 10 + (p2[i] - 'a');
        }
        else {
            v2 = 0;
        }

        // 异或运算并转换为字符
        int xor_val = v1 ^ v2;
        result[i] = (xor_val < 10) ? ('0' + xor_val) : ('A' + xor_val - 10);
    }
    result[n] = '\0'; // 设置字符串结尾
}

// 有限域GF(2^8)上的乘法
unsigned char FieldMult(unsigned char a, unsigned char b) {
    unsigned char result = 0;

    // 遍历b的每一位（共8位）
    for (int i = 0; i < 8; i++) {
        // 如果b当前最低位为1，将a累加到结果p中（GF(2)加法，即异或）
        if (b & 1) {
            result ^= a;
        }
        b >>= 1;

        // a左移一位
        // 检查左移后是否溢出（即原a的最高位是否为1，通过a & 0x80判断）
        // 如果溢出，则与0x1B（0x11B去掉最高位）异或
        a = (a << 1) ^ ((a & 0x80) ? 0x1B : 0);
    }
    return result;
}

// 字节的循环移位
void RotWord(char* p, char* result) {
    // p 为32位（即4字节，8位十六进制数），长度为8
    // 结果储存在result中（4个字节，即8位16进制数）

    char temp1 = p[0];
    char temp2 = p[1];
    for (int i = 0; i < 6; i++) {
        result[i] = p[i + 2];
    }
    result[6] = temp1;
    result[7] = temp2;
    result[8] = '\0';
}

// 字节的S盒代换
void SubWord(char* p, char* result) {
    // p 为32位（即4字节，8位十六进制数），长度为8
    // 结果储存在result中（4个字节，即8位16进制数）

    char temp[3]{};
    for (int i = 0; i < 4; i++) {
        intToHexString(S_box[hex1ToDec(p[i * 2])][hex1ToDec(p[i * 2 + 1])], temp);
        result[i * 2] = temp[0];
        result[i * 2 + 1] = temp[1];
    }
    result[8] = '\0';
}

// 密钥编排
void KeyExpansion(char* key, char** w) {
    // key 为128位（即32位十六进制数），长度为32
    // 结果储存在w中（大小为44的字符串数组，每个字符串为4字节，即8位十六进制数）

    char* RCon[10];
    for (int i = 0; i < 10; i++) {
        RCon[i] = new char[9];
        RCon[i][8] = '\0';
    }
    strcpy_s(RCon[0], 9, "01000000");
    strcpy_s(RCon[1], 9, "02000000");
    strcpy_s(RCon[2], 9, "04000000");
    strcpy_s(RCon[3], 9, "08000000");
    strcpy_s(RCon[4], 9, "10000000");
    strcpy_s(RCon[5], 9, "20000000");
    strcpy_s(RCon[6], 9, "40000000");
    strcpy_s(RCon[7], 9, "80000000");
    strcpy_s(RCon[8], 9, "1B000000");
    strcpy_s(RCon[9], 9, "36000000");

    for (int i = 0; i < 4; i++) {
        w[i][0] = key[8 * i + 0];
        w[i][1] = key[8 * i + 1];
        w[i][2] = key[8 * i + 2];
        w[i][3] = key[8 * i + 3];
        w[i][4] = key[8 * i + 4];
        w[i][5] = key[8 * i + 5];
        w[i][6] = key[8 * i + 6];
        w[i][7] = key[8 * i + 7];
    }
    
    char temp[9]{};
    temp[8] = '\0';

    for (int i = 4; i < 44; i++) {
        strcpy_s(temp, 9, w[i - 1]);
        if (i % 4 == 0) {
            RotWord(temp, temp);
            SubWord(temp, temp);
            xor_string(temp, RCon[i / 4 - 1], 8, temp);
        }
        xor_string(w[i - 4], temp, 8, w[i]);
    }

    for (int i = 0; i < 44; i++) {
        w[i][8] = '\0';
    }

    for (int i = 0; i < 10; i++) {
        delete[] RCon[i];
    }
}

// AddRoundKey操作
void AddRoundKey(char* result, char* plaintext, char* key, int n) {
    char* roundKey[44]{};
    for (int i = 0; i < 44; i++) {
        roundKey[i] = new char[9];
    }
    KeyExpansion(key, roundKey);
    char temp[33]{};
    strcat_s(temp, _countof(temp), roundKey[n * 4 - 4]);
    strcat_s(temp, _countof(temp), roundKey[n * 4 - 3]);
    strcat_s(temp, _countof(temp), roundKey[n * 4 - 2]);
    strcat_s(temp, _countof(temp), roundKey[n * 4 - 1]);
    xor_string(plaintext, temp, 32, result);
    result[32] = '\0';

    for (int i = 0; i < 44; i++) {
        delete[] roundKey[i];
    }
}
 
// SubBytes操作
void SubBytes(char* result, char* initial) {
    char temp[3]{};
    for (int i = 0; i < 16; i++) {
        intToHexString(S_box[hex1ToDec(initial[i * 2])][hex1ToDec(initial[i * 2 + 1])], temp);
        result[i * 2] = temp[0];
        result[i * 2 + 1] = temp[1];
    }
    result[32] = '\0';
}

// ShiftRows操作
void ShiftRows(char* result, char* initial) {
    result[0] = initial[0];
    result[1] = initial[1];
    result[2] = initial[10];
    result[3] = initial[11];
    result[4] = initial[20];
    result[5] = initial[21];
    result[6] = initial[30];
    result[7] = initial[31];
    result[8] = initial[8];
    result[9] = initial[9];
    result[10] = initial[18];
    result[11] = initial[19];
    result[12] = initial[28];
    result[13] = initial[29];
    result[14] = initial[6];
    result[15] = initial[7];
    result[16] = initial[16];
    result[17] = initial[17];
    result[18] = initial[26];
    result[19] = initial[27];
    result[20] = initial[4];
    result[21] = initial[5];
    result[22] = initial[14];
    result[23] = initial[15];
    result[24] = initial[24];
    result[25] = initial[25];
    result[26] = initial[2];
    result[27] = initial[3];
    result[28] = initial[12];
    result[29] = initial[13];
    result[30] = initial[22];
    result[31] = initial[23];
    result[32] = '\0';
}

// MixColumns操作
void MixColumns(char* result, char* initial) {
    int gfMul_temp1, gfMul_temp2, gfMul_temp3, gfMul_temp4, gfMul_temp5, gfMul_temp6, gfMul_temp7, gfMul_temp8;
    char t0[3]{}, t1[3]{}, t2[3]{}, t3[3]{};
    char u0[3]{}, u1[3]{}, u2[3]{}, u3[3]{};
    char temp1[3]{}, temp2[3]{}, temp3[3]{}, temp4[3]{}, temp5[3]{}, temp6[3]{}, temp7[3]{}, temp8[3]{};
    char temp01[3]{}, temp02[3];

    for (int i = 0; i < 32; i += 8) {
        t0[0] = initial[i], t0[1] = initial[i + 1], t0[2] = '\0';
        t1[0] = initial[i + 2], t1[1] = initial[i + 3], t1[2] = '\0';
        t2[0] = initial[i + 4], t2[1] = initial[i + 5], t2[2] = '\0';
        t3[0] = initial[i + 6], t3[1] = initial[i + 7], t3[2] = '\0';

        gfMul_temp1 = (int)FieldMult((unsigned char)02, (unsigned char)(16 * hex1ToDec(t0[0]) + hex1ToDec(t0[1])));
        gfMul_temp2 = (int)FieldMult((unsigned char)03, (unsigned char)(16 * hex1ToDec(t1[0]) + hex1ToDec(t1[1])));
        gfMul_temp3 = (int)FieldMult((unsigned char)02, (unsigned char)(16 * hex1ToDec(t1[0]) + hex1ToDec(t1[1])));
        gfMul_temp4 = (int)FieldMult((unsigned char)03, (unsigned char)(16 * hex1ToDec(t2[0]) + hex1ToDec(t2[1])));
        gfMul_temp5 = (int)FieldMult((unsigned char)02, (unsigned char)(16 * hex1ToDec(t2[0]) + hex1ToDec(t2[1])));
        gfMul_temp6 = (int)FieldMult((unsigned char)03, (unsigned char)(16 * hex1ToDec(t3[0]) + hex1ToDec(t3[1])));
        gfMul_temp7 = (int)FieldMult((unsigned char)02, (unsigned char)(16 * hex1ToDec(t3[0]) + hex1ToDec(t3[1])));
        gfMul_temp8 = (int)FieldMult((unsigned char)03, (unsigned char)(16 * hex1ToDec(t0[0]) + hex1ToDec(t0[1])));

        intToHexString(gfMul_temp1, temp1);
        intToHexString(gfMul_temp2, temp2);
        intToHexString(gfMul_temp3, temp3);
        intToHexString(gfMul_temp4, temp4);
        intToHexString(gfMul_temp5, temp5);
        intToHexString(gfMul_temp6, temp6);
        intToHexString(gfMul_temp7, temp7);
        intToHexString(gfMul_temp8, temp8);

        xor_string(temp1, temp2, 2, temp01);
        xor_string(temp01, t2, 2, temp02);
        xor_string(temp02, t3, 2, u0);
        xor_string(temp3, temp4, 2, temp01);
        xor_string(temp01, t3, 2, temp02);
        xor_string(temp02, t0, 2, u1);
        xor_string(temp5, temp6, 2, temp01);
        xor_string(temp01, t0, 2, temp02);
        xor_string(temp02, t1, 2, u2);
        xor_string(temp7, temp8, 2, temp01);
        xor_string(temp01, t1, 2, temp02);
        xor_string(temp02, t2, 2, u3);

        result[i] = u0[0];
        result[i + 1] = u0[1];
        result[i + 2] = u1[0];
        result[i + 3] = u1[1];
        result[i + 4] = u2[0];
        result[i + 5] = u2[1];
        result[i + 6] = u3[0];
        result[i + 7] = u3[1];
    }
}

// AES加密（选择128比特的密钥）
void AES_128(char* plaintext, char* key, char* ciphertext) {
    char state0[33]{};
    char state1[33]{};
    AddRoundKey(state0, plaintext, key, 1);
    for (int i = 0; i < 9; i++) {
        SubBytes(state1, state0);
        ShiftRows(state0, state1);
        MixColumns(state1, state0);
        AddRoundKey(state0, state1, key, i + 2);
    }
    SubBytes(state1, state0);
    ShiftRows(state0, state1);
    AddRoundKey(state1, state0, key, 11);
    strcpy_s(ciphertext, 33, state1);
}

int main() {
    char plaintext[33];
    char key[33];
    char ciphertext[33];

    cin >> key;
    cin >> plaintext;
    plaintext[32] = '\0';
    key[32] = '\0';

    AES_128(plaintext, key, ciphertext);
    cout << ciphertext << endl;

    return 0;
}