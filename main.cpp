
#include <iostream>
#include <cmath>
#include <iomanip>
#include <utility>
#include <windows.h>
using namespace std;


// used double for better floating point accuracy
// since cos(pi) = -1
const double PI = acos(-1.0);

pair<double, double> cordic(double degree, int n) {
    // deg to radian
    double target = degree * PI / 180.0;

    // initial coord (1, 0)
    double x = 1.0;
    double y = 0.0;
    double z = target;

    // adjust vector size
    double K = 1.0;

    for (int i = 0; i < n; i++) {
        double angle = atan(pow(2.0, -i));

        // in cordic, we use angle of atan(2^-i) for faster calculation
        double t = pow(2.0, -i);

        
        int direction;

        // rotate left if we're smaller than the tharget
        if(z >= 0)
            direction = 1;
        // rotate right if we're bigger than the target
        else
            direction = -1;

        // update coordinate (pre calculated formula)
        double next_x = x - direction * t * y;
        double next_y = y + direction * t * x;

        x = next_x;
        y = next_y;

        // calculate direction left
        z -= direction * angle;

        // what we need to multiply to get vector with length of 1
        K /= sqrt(1.0 + t * t);
    }

    // normalize the vector to 1
    x *= K;
    y *= K;

    return {x, y};
}

int main() {
    double degree;
    int n;
// 콘솔 입출력 인코딩을 UTF-8로 설정
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    cout << "각도(라디안으로): ";
    cin >> degree;

    cout << "반복 횟수(몇번 각도 수정): ";
    cin >> n;

    pair<double, double> result = cordic(degree, n);

    //cout << result.first << "," << (float)result.second;

    cout << "\n[CORDIC 결과]\n";
    cout << "cos: " << result.first << '\n';
    cout << "sin: " << result.second << '\n';

    cout << "\n[표준 라이브러리 결과]\n";
    cout << "cos: " << cos(degree * PI / 180.0) << '\n';
    cout << "sin: " << sin(degree * PI / 180.0) << '\n';

    cout << "\n[절대 오차]\n";
    cout << "cos: " << abs(result.first - cos(degree * PI / 180.0)) << '\n';
    cout << "sin: " << abs(result.second - sin(degree * PI / 180.0)) << '\n';

    return 0;
}
