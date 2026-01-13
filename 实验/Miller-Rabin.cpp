#include <iostream>
#include <cstdlib>
#include <ctime>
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

// 计算分解n-1=m*2^k的k值
int get_k(long long n) {
    int k = 0;
    long long temp = n - 1;
    while (temp % 2 == 0 && temp > 0) {
        temp /= 2;
        k++;
    }
    return k;
}

// 计算分解n-1=m*2^k的m值
long long get_m(long long n) {
    long long m = n - 1;
    int k = get_k(n);
    while (k--) {
        m /= 2;
    }
    return m;
}

// Miller-Rabin算法对n进行素性检测，迭代次数为x
bool Miller_Rabin(long long n, int x) {
    if (n == 2 || n == 3 || n == 5 || n == 7) {
        return true;
    }
    if ((n % 2 == 0 && n != 2) || (n % 3 == 0 && n != 3) || (n % 5 == 0 && n != 5) || (n % 7 == 0 && n != 7)) {
        return false;
    }

    int k = get_k(n);
    long long m = get_m(n);
    srand(time(0)); // 初始化随机种子（基于当前时间）
    while (x--) {
        int a = rand() % (n - 3) + 2;;
        long long b = squareAndMultiply(a, m, n);
        if (b == 1) {
            return true;
        }
        for (int i = 0; i < k; i++) {
            if (b == n - 1) {
                return true;
            }
            else {
                b = multiplyMod(b, b, n);
            }
        }
    }
    return false;
}

int main() {
    long long n;
    cin >> n;
    cout << (Miller_Rabin(n, 1) ? "Yes" : "No") << endl;
}
