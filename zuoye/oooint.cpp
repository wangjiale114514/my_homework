#include <bits/stdc++.h>
using namespace std;
string big_int_add(string a, string b) {
    string result = "";
    int i = a.size() - 1, j = b.size() - 1, jin = 0;
    while(i >= 0 || j >= 0 || jin) {
        int sum = jin;
        if(i >= 0) sum = sum + (a[i] - '0');
        if(j >= 0) sum = sum + (b[j] - '0');
        result = result + (char)(sum % 10 + '0');
        jin = sum / 10;
        i = i - 1;
        j = j - 1;
    }
    string res = "";
    for(int k = result.size() - 1; k >= 0; k--) {
        res = res + result[k];
    }
    return res;
}
string big_int_sub(string a, string b) {
    string result = "";
    int i = a.size() - 1, j = b.size() - 1, jie = 0;
    while(i >= 0) {
        int cha = (a[i] - '0') - jie;
        if(j >= 0) cha = cha - (b[j] - '0');
        if(cha < 0) {
            cha = cha + 10;
            jie = 1;
        } else {
            jie = 0;
        }
        result = result + (char)(cha + '0');
        i = i - 1;
        j = j - 1;
    }
    int k = result.size() - 1;
    while(k > 0 && result[k] == '0') {
        k = k - 1;
    }
    string res = "";
    for(int p = k; p >= 0; p--) {
        res = res + result[p];
    }
    return res;
}

string big_int_mul(string a, string b) {
    int n = a.size(), m = b.size();
    string result = "";
    for(int i = 0; i < n + m; i++) result = result + '0';
    for(int i = n - 1; i >= 0; i--) {
        for(int j = m - 1; j >= 0; j--) {
            int cheng = (a[i] - '0') * (b[j] - '0');
            int he = cheng + (result[i + j + 1] - '0');
            result[i + j + 1] = (char)(he % 10 + '0');
            result[i + j] = result[i + j] + (he / 10);
        }
    }
    int pos = 0;
    while(pos < result.size() && result[pos] == '0') {
        pos = pos + 1;
    }
    if(pos == result.size()) return "0";
    
    string res = "";
    for(int i = pos; i < result.size(); i++) {
        res = res + result[i];
    }
    return res;
}

string big_int_mul_v2(string a, string b) {
    int n = a.size(), m = b.size();
    vector<int> result(n + m, 0);
    for(int i = n - 1; i >= 0; i--) {
        for(int j = m - 1; j >= 0; j--) {
            result[i + j + 1] += (a[i] - '0') * (b[j] - '0');
        }
    }
    for(int i = n + m - 1; i > 0; i--) {
        result[i - 1] += result[i] / 10;
        result[i] %= 10;
    }
    string res = "";
    int pos = 0;
    while(pos < result.size() && result[pos] == 0) pos++;
    if(pos == result.size()) return "0";
    
    for(int i = pos; i < result.size(); i++) {
        res = res + (char)(result[i] + '0');
    }
    return res;
}

string big_int_div(string a, string b) {
    if(b == "0") return "Error";
    if(a.size() < b.size() || (a.size() == b.size() && a < b)) return "0";
    
    string result = "", cur = "";
    for(int k = 0; k < a.size(); k++) {
        cur = cur + a[k];
        int count = 0;
        while(cur.size() > b.size() || (cur.size() == b.size() && cur >= b)) {
            cur = big_int_sub(cur, b);
            count = count + 1;
        }
        result = result + (char)(count + '0');
    }
    
    int pos = 0;
    while(pos < result.size() && result[pos] == '0') {
        pos = pos + 1;
    }
    if(pos == result.size()) return "0";
    
    string res = "";
    for(int i = pos; i < result.size(); i++) {
        res = res + result[i];
    }
    return res;
}
int main() {
    ios::sync_with_stdio(false);
    cout.tie(nullptr);
    cin.tie(nullptr);
    
    string s1, s2;
    char op;
    
    cin >> s1 >> op >> s2;
    
    string result;
    if(op == '+') result = big_int_add(s1, s2);
    else if(op == '-') result = big_int_sub(s1, s2);
    else if(op == '*') result = big_int_mul_v2(s1, s2);
    else if(op == '/') result = big_int_div(s1, s2);
    
    cout << result << endl;
    
    return 0;
}
