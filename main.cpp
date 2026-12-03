
#include <iostream>
#include <cmath>
#include <iomanip>
#include <utility>
#include <windows.h>

#include "cordic.hpp"
using namespace std;

const double PI = acos(-1.0);



int main() {
    double degree;
    int n;


    // cout << "angle(degree): ";
    // cin >> degree;

    // cout << "rep: ";
    // cin >> n;

    pair<double, double> result = cordic(degree, n);

    //cout << result.first << "," << (float)result.second;

    // cout << "\n[CORDIC result]\n";
    // cout << "cos: " << result.first << '\n';
    // cout << "sin: " << result.second << '\n';

    // cout << "\n[standard library result]\n";
    // cout << "cos: " << cos(degree * PI / 180.0) << '\n';
    // cout << "sin: " << sin(degree * PI / 180.0) << '\n';

    // cout << "\n[abs err]\n";
    // cout << "cos: " << abs(result.first - cos(degree * PI / 180.0)) << '\n';
    // cout << "sin: " << abs(result.second - sin(degree * PI / 180.0)) << '\n';
    int rep_cnt = 4;
    cout<<"[";
    for(double i = 1; i < 30; i++)
    {
        cout<< std::fixed << std::setprecision(25) << abs(cordic(75, i).second - sin(75 * PI / 180)) <<",\n";
    }
    cout<<"]";
    return 0;
}
