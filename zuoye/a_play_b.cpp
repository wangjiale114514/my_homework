#include <bits/stdc++.h>
using namespace std;
int main () {
    ios::sync_with_stdio(false);
    cout.tie(nullptr);
    cin.tie(nullptr);
    double a;
    char b;
    double c;
    cin >> a >> b >> c;
    if (b == '+') cout << a + c;
    if (b == '-') cout << a - c;
    if (b == '*') cout << a * c;
    if (b == '/') cout << a / c;
    return 0;
}