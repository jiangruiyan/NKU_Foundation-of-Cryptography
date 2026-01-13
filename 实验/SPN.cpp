#include <iostream>
#include <string>
#include <cstring>
using namespace std;

// 忽略空格读取，只以换行作为分隔
void process_line(const string& input, char* dest, int max_len) {
    int idx = 0;
    for (char c : input) {
        if (c != ' ' && idx < max_len - 1) { 
            // 要保留一个位置给'\0'
            dest[idx++] = c;
        }
    }
    dest[idx] = '\0'; // 字符串终止符
}

// 定义异或运算，将结果储存在res中
char xor_char(char c1, char c2) {
    return (c1 != c2 ? '1' : '0');
}
void xor_string(char* c1, char* c2, char* res) {
    for (int i = 0; i < 16; i++) {
        res[i] = xor_char(c1[i], c2[i]);
    }
    res[16] = '\0';
}

// 定义代换substitution
void sub_4bits(char* u) {
    // 传入4位参数
    if (u[0] == '0' && u[1] == '0' && u[2] == '0' && u[3] == '0') { // π_s(0) = E
        u[0] = '1', u[1] = '1', u[2] = '1', u[3] = '0';
        return;
    }
    if (u[0] == '0' && u[1] == '0' && u[2] == '0' && u[3] == '1') { // π_s(1)=4
        u[0] = '0', u[1] = '1', u[2] = '0', u[3] = '0';
        return;
    }
    if (u[0] == '0' && u[1] == '0' && u[2] == '1' && u[3] == '0') { // π_s(2)=D
        u[0] = '1', u[1] = '1', u[2] = '0', u[3] = '1';
        return;
    }
    if (u[0] == '0' && u[1] == '0' && u[2] == '1' && u[3] == '1') { // π_s(3)=1
        u[0] = '0', u[1] = '0', u[2] = '0', u[3] = '1';
        return;
    }
    if (u[0] == '0' && u[1] == '1' && u[2] == '0' && u[3] == '0') { // π_s(4)=2
        u[0] = '0', u[1] = '0', u[2] = '1', u[3] = '0';
        return;
    }
    if (u[0] == '0' && u[1] == '1' && u[2] == '0' && u[3] == '1') { // π_s(5) = F
        u[0] = '1', u[1] = '1', u[2] = '1', u[3] = '1';
        return;
    }
    if (u[0] == '0' && u[1] == '1' && u[2] == '1' && u[3] == '0') { // π_s(6)=B
        u[0] = '1', u[1] = '0', u[2] = '1', u[3] = '1';
        return;
    }
    if (u[0] == '0' && u[1] == '1' && u[2] == '1' && u[3] == '1') { // π_s(7)=8
        u[0] = '1', u[1] = '0', u[2] = '0', u[3] = '0';
        return;
    }
    if (u[0] == '1' && u[1] == '0' && u[2] == '0' && u[3] == '0') { // π_s(8)=3
        u[0] = '0', u[1] = '0', u[2] = '1', u[3] = '1';
        return;
    }
    if (u[0] == '1' && u[1] == '0' && u[2] == '0' && u[3] == '1') { // π_s(9)=A
        u[0] = '1', u[1] = '0', u[2] = '1', u[3] = '0';
        return;
    }
    if (u[0] == '1' && u[1] == '0' && u[2] == '1' && u[3] == '0') { // π_s(A)=6
        u[0] = '0', u[1] = '1', u[2] = '1', u[3] = '0';
        return;
    }
    if (u[0] == '1' && u[1] == '0' && u[2] == '1' && u[3] == '1') { // π_s(B)=C
        u[0] = '1', u[1] = '1', u[2] = '0', u[3] = '0';
        return;
    }
    if (u[0] == '1' && u[1] == '1' && u[2] == '0' && u[3] == '0') { // π_s(C)=5
        u[0] = '0', u[1] = '1', u[2] = '0', u[3] = '1';
        return;
    }
    if (u[0] == '1' && u[1] == '1' && u[2] == '0' && u[3] == '1') { // π_s(D)=9
        u[0] = '1', u[1] = '0', u[2] = '0', u[3] = '1';
        return;
    }
    if (u[0] == '1' && u[1] == '1' && u[2] == '1' && u[3] == '0') { // π_s(E)=0
        u[0] = '0', u[1] = '0', u[2] = '0', u[3] = '0';
        return;
    }
    if (u[0] == '1' && u[1] == '1' && u[2] == '1' && u[3] == '1') { // π_s(F)=7
        u[0] = '0', u[1] = '1', u[2] = '1', u[3] = '1';
        return;
    }
}
void substitution(char* ur) {
    // 传入16位参数
    char ch1[5]{};
    char ch2[5]{};
    char ch3[5]{};
    char ch4[5]{};
    for (int i = 0; i < 4; i++) {
        ch1[i] = ur[i];
        ch2[i] = ur[i + 4];
        ch3[i] = ur[i + 8];
        ch4[i] = ur[i + 12];
    }
    sub_4bits(ch1);
    sub_4bits(ch2);
    sub_4bits(ch3);
    sub_4bits(ch4);
    for (int i = 0; i < 4; i++) {
        ur[i] = ch1[i];
        ur[i + 4] = ch2[i];
        ur[i + 8] = ch3[i];
        ur[i + 12] = ch4[i];
    }
}

// 定义置换permutation
void permutation(char* vr) {
    // 传入16位参数
    char temp[17]{};
    temp[0] = vr[0];
    temp[1] = vr[4];
    temp[2] = vr[8];
    temp[3] = vr[12];
    temp[4] = vr[1];
    temp[5] = vr[5];
    temp[6] = vr[9];
    temp[7] = vr[13];
    temp[8] = vr[2];
    temp[9] = vr[6];
    temp[10] = vr[10];
    temp[11] = vr[14];
    temp[12] = vr[3];
    temp[13] = vr[7];
    temp[14] = vr[11];
    temp[15] = vr[15];
    temp[16] = '\0';
    for (int i = 0; i < 16; i++) {
        vr[i] = temp[i];
    }
}

// 得到密钥K_i
void key_i(char* K, int i, char* K_i) {
    // 传入32位参数K
    for (int j = 0; j < 16; j++) {
        K_i[j] = K[4 * (i - 1) + j];
    }
}

// 实现SPN，将密文存储在ct中（假设l = m = Nr = 4）
void SPNenc(char* pt, char* key, char* ct) {
    char K_1[17]{};
    char K_2[17]{};
    char K_3[17]{};
    char K_4[17]{};
    char K_5[17]{};
    key_i(key, 1, K_1);
    key_i(key, 2, K_2);
    key_i(key, 3, K_3);
    key_i(key, 4, K_4);
    key_i(key, 5, K_5);

    char temp[17]{};
    for (int i = 0; i < 16; i++) {
        temp[i] = pt[i];
    }
    xor_string(temp, K_1, temp); // temp变为u_1
    substitution(temp); // temp变为v_1
    permutation(temp); // temp变为w_1
    xor_string(temp, K_2, temp); // temp变为u_2
    substitution(temp); // temp变为v_2
    permutation(temp); // temp变为w_2
    xor_string(temp, K_3, temp); // temp变为u_3
    substitution(temp); // temp变为v_3
    permutation(temp); // temp变为w_3
    xor_string(temp, K_4, temp); // temp变为u_4
    substitution(temp); // temp变为v_4
    xor_string(temp, K_5, ct);
}

int main() {
    char x[17], K[33], y[17];  // 定义16位明文、32位密钥、16位密文
    string line;

    // 读取第一行明文并处理
    getline(cin, line);
    process_line(line, x, 17);
    x[16] = '\0';
    // 读取第二行密钥并处理
    getline(cin, line);
    process_line(line, K, 33);
    K[32] = '\0';

    // 输出密文
    SPNenc(x, K, y);
    y[16] = '\0';
    for (int i = 0; i < 16; i++) {
        cout << y[i];
        if (i == 3 || i == 7 || i == 11) {
            cout << " ";
        }
    }
    cout << endl;
    return 0;
}