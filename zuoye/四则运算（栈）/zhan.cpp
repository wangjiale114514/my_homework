#include <bits/stdc++.h>
using namespace std;

stack<long long> num_st;
stack<char> op_st;

int get_pri(char c) {
    if(c == '*' || c == '/') return 2;
    if(c == '+' || c == '-') return 1;
    return 0;
}

long long cal(long long a, long long b, char c) {
    if(c == '+') return a + b;
    if(c == '-') return a - b;
    if(c == '*') return a * b;
    if(c == '/') return a / b;
    return 0;
}

vector<string> infix_to_postfix(string s) {
    vector<string> post;
    stack<char> op;
    
    for(int i = 0; i < s.size(); i++) {
        char ch = s[i];
        if(ch == ' ') continue;
        
        if(ch >= '0' && ch <= '9') {
            string num = "";
            while(i < s.size() && ((s[i] >= '0' && s[i] <= '9') || s[i] == ' ')) {
                if(s[i] != ' ') num = num + s[i];
                i++;
            }
            i--;
            post.push_back(num);
        } 
        else if(ch == '(') {
            op.push(ch);
        }
        else if(ch == ')') {
            while(!op.empty() && op.top() != '(') {
                string tmp = "";
                tmp = tmp + op.top();
                post.push_back(tmp);
                op.pop();
            }
            op.pop();
        }
        else {
            while(!op.empty() && op.top() != '(' && get_pri(ch) <= get_pri(op.top())) {
                string tmp = "";
                tmp = tmp + op.top();
                post.push_back(tmp);
                op.pop();
            }
            op.push(ch);
        }
    }
    
    while(!op.empty()) {
        string tmp = "";
        tmp = tmp + op.top();
        post.push_back(tmp);
        op.pop();
    }
    
    return post;
}

long long calc_postfix(vector<string> post) {
    stack<long long> st;
    
    for(int i = 0; i < post.size(); i++) {
        string s = post[i];
        
        if(s.size() == 1 && (s[0] == '+' || s[0] == '-' || s[0] == '*' || s[0] == '/')) {
            long long b = st.top(); st.pop();
            long long a = st.top(); st.pop();
            long long res = cal(a, b, s[0]);
            st.push(res);
        } else {
            long long num = 0;
            int flag = 1;
            int start = 0;
            
            if(s[0] == '-') {
                flag = -1;
                start = 1;
            }
            
            for(int j = start; j < s.size(); j++) {
                num = num * 10 + (s[j] - '0');
            }
            st.push(num * flag);
        }
    }
    
    return st.top();
}

int main() {
    for(int i = 1; i <= 20; i++) {
        char in[10], out[10];
        sprintf(in, "%02d.in", i);
        sprintf(out, "%02d.out", i);
        
        freopen(in, "r", stdin);
        freopen(out, "w", stdout);
        
        string s;
        getline(cin, s);
        
        vector<string> post = infix_to_postfix(s);
        long long ans = calc_postfix(post);
        
        cout << ans << endl;
    }
    
    return 0;
}