#include <iostream>
using namespace std;

// 模乘函数，计算a*b(mod mod)
long long multiplyMod(long long a, long long b, long long mod) {
    long long res = 0;
    a %= mod;
    while (b > 0) {
        if (b % 2 == 1)
            res = (res + a) % mod;
        a = (a * 2) % mod;
        b /= 2;
    }
    return res;
}

// 使用平方-乘算法进行模幂运算，计算base^exp(mod mod)
long long squareAndMultiply(long long base, long long exp, long long mod) {
    long long result = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp % 2 == 1) {
            result = multiplyMod(result, base, mod);
        }
        base = multiplyMod(base, base, mod);
        exp >>= 1;
    }
    return result;
}

// 扩展欧几里得算法求逆元，使用long long类型
long long modInverse(long long a, long long b) {
    long long mod = b;
    long long s0 = 1, s1 = 0;
    while (b != 0) {
        long long quotient = a / b;
        long long temp = b;
        b = a % b;
        a = temp;
        temp = s1;
        s1 = s0 - quotient * s1;
        s0 = temp;
    }
    if (a != 1) {
        return -1; // 无逆元，但题目保证存在
    }
    if (s0 < 0) {
        s0 += mod;
    }
    return s0;
}

int main() {
    long long p, q, e, c;
    cin >> p >> q;
    cin >> e >> c;

    long long n = p * q;
    c %= n;
    long long phi = (p - 1) * (q - 1);
    long long d = modInverse(e, phi);
    long long m = squareAndMultiply(c, d, n);

    cout << m << endl;
}