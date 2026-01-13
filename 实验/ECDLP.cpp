#include <iostream>
using namespace std;

//点类
class Point {
public:
	int x;
	int y;
	bool isInfinity = false;
};

//椭圆曲线类
class EllipticCurve {
public:
	//椭圆曲线E_p(a,b):y^2≡x^3+ax+b(mod p)
	int p;
	int a;
	int b;
	EllipticCurve(int p, int a, int b) {
		this->p = p;
		this->a = a;
		this->b = b;
	}

	//判断是否为椭圆曲线
	bool isEllipticCurve();
	//判断给定的点是否在椭圆曲线上
	bool isOnEC(Point P);
	//计算P+Q
	Point addPoint(Point P, Point Q);
	//使用“倍加-和”算法计算mP（其中m <= ord(P)）
	Point DoubleAndAdd(int m, Point P);
};

//其他函数
//判断是否为大于3的质数
bool isPrime3(int a) {
	if (a <= 3) {
		return false;
	}
	bool judge = true;
	for (int i = 2; i * i <= a; i++) {
		if (a % i == 0) {
			judge = false;
			break;
		}
	}
	return judge;
}

//求逆元a^(-1)(mod b)
long long modInverse(long long a, long long b) {
	long long mod = b;
	long long s = 0;
	long long s0 = 1, s1 = 0;
	long long m = 0;
	while (a % b != 0) {
		s = s0 - (a / b) * s1;
		s0 = s1;
		s1 = s;
		m = a % b;
		a = b;
		b = m;
	}
	while (s < 0) {
		s += mod;
	}
	return s;
}

bool EllipticCurve::isEllipticCurve() {
	//p为大于3的质数并且4a^3+27b^2不被p整除即为椭圆曲线
	return isPrime3(p) && (4 * a * a * a + 27 * b * b) % p != 0;
}
bool EllipticCurve::isOnEC(Point P) {
	return (P.isInfinity == true) || ((P.y * P.y - P.x * P.x * P.x - a * P.x - b) % p == 0);
}
Point EllipticCurve::addPoint(Point P, Point Q) {
	if (P.isInfinity == true) {
		return Q;
	}//O + Q = Q
	if (Q.isInfinity == true) {
		return P;
	}//P + O = P
	Point R;
	int k;
	if (P.x == Q.x) {
		if ((P.y + Q.y) % p == 0) {
			R.isInfinity = true;
			return R;
		}//P + Q = O
		k = ((3 * P.x * P.x + a) * modInverse(2 * P.y, p)) % p;
	}
	else {
		k = ((Q.y - P.y) * modInverse(Q.x - P.x, p)) % p;
	}
	R.x = (k * k - P.x - Q.x) % p;
	while (R.x < 0) {
		R.x += p;
	}
	R.y = (k * (P.x - R.x) - P.y) % p;
	while (R.y < 0) {
		R.y += p;
	}
	R.isInfinity = false;
	return R;
}
Point EllipticCurve::DoubleAndAdd(int m, Point P) {
	Point mP;
	mP.isInfinity = true;
	while (m > 0) {
		if (m % 2 == 1) {
			mP = addPoint(mP, P);
		}
		P = addPoint(P, P);
		m /= 2;
	}
	return mP;
}



int main() {

	int a, b, p;
	cin >> a >> b >> p;
	//p %= 2147483648;
	int x, y, X, Y;
	cin >> x >> y >> X >> Y;

	EllipticCurve e(p, a, b);
	//if (!e.isEllipticCurve()) {
	//	cout << "不是非奇异椭圆曲线！" << endl;
	//	return 0;
	//}

	Point P;
	P.x = x;
	P.y = y;
	//if (!e.isOnEC(P)) {
	//	cout << "输入的点不在椭圆曲线上！" << endl;
	//	return 0;
	//}

	if ((X == -1 && Y == -1) || (x == -1 && y == -1)) {
		cout << 0 << endl;
		return 0;
	}

	for (int k = 0; k < 65536; k++) {
		if (e.DoubleAndAdd(k, P).x == X && e.DoubleAndAdd(k, P).y == Y) {
			cout << k << endl;
		}
	}

	return 0;
}