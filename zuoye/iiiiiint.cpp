#include <bits/stdc++.h>
using namespace std;

long long out_high = 0;
long long out_low = 0;

void add128(long long a_h, long long a_l, long long b_h, long long b_l) {
    unsigned long long low = (unsigned long long)a_l + (unsigned long long)b_l;
    unsigned long long jin = (low < (unsigned long long)a_l) ? 1 : 0;
    unsigned long long high = (unsigned long long)a_h + (unsigned long long)b_h + jin;
    out_high = (long long)high;
    out_low = (long long)low;
}

void sub128(long long a_h, long long a_l, long long b_h, long long b_l) {
    unsigned long long a_h_u = (unsigned long long)a_h;
    unsigned long long a_l_u = (unsigned long long)a_l;
    unsigned long long b_h_u = (unsigned long long)b_h;
    unsigned long long b_l_u = (unsigned long long)b_l;
    
    unsigned long long low = a_l_u - b_l_u;
    unsigned long long borrow = (a_l_u < b_l_u) ? 1 : 0;
    unsigned long long high = a_h_u - b_h_u - borrow;
    
    out_high = (long long)high;
    out_low = (long long)low;
}

void mul128(long long a_h, long long a_l, long long b_h, long long b_l) {
    unsigned long long ah = (unsigned long long)a_h;
    unsigned long long al = (unsigned long long)a_l;
    unsigned long long bh = (unsigned long long)b_h;
    unsigned long long bl = (unsigned long long)b_l;
    
    unsigned long long a0 = al & 0xFFFFFFFF;
    unsigned long long a1 = (al >> 32) & 0xFFFFFFFF;
    unsigned long long a2 = ah & 0xFFFFFFFF;
    unsigned long long a3 = (ah >> 32) & 0xFFFFFFFF;
    
    unsigned long long b0 = bl & 0xFFFFFFFF;
    unsigned long long b1 = (bl >> 32) & 0xFFFFFFFF;
    unsigned long long b2 = bh & 0xFFFFFFFF;
    unsigned long long b3 = (bh >> 32) & 0xFFFFFFFF;
    
    unsigned long long p[8] = {0};
    
    p[0] = a0 * b0;
    p[1] = a0 * b1 + a1 * b0;
    p[2] = a0 * b2 + a1 * b1 + a2 * b0;
    p[3] = a0 * b3 + a1 * b2 + a2 * b1 + a3 * b0;
    p[4] = a1 * b3 + a2 * b2 + a3 * b1;
    p[5] = a2 * b3 + a3 * b2;
    p[6] = a3 * b3;
    
    for(int i = 0; i < 7; i++) {
        p[i+1] += p[i] >> 32;
        p[i] &= 0xFFFFFFFF;
    }
    
    out_low = (long long)(p[0] | (p[1] << 32));
    out_high = (long long)(p[2] | (p[3] << 32));
}

void div128(long long a_h, long long a_l, long long b_h, long long b_l) {
    if(b_h == 0 && b_l == 0) {
        cout << "Error\n";
        return;
    }
    
    int fu_a = (a_h >> 63) & 1;
    int fu_b = (b_h >> 63) & 1;
    int fu = fu_a ^ fu_b;
    
    unsigned long long ah, al, bh, bl;
    if(fu_a) {
        ah = (unsigned long long)(~a_h);
        al = (unsigned long long)(~a_l) + 1;
        if(al == 0) ah++;
    } else {
        ah = (unsigned long long)a_h;
        al = (unsigned long long)a_l;
    }
    if(fu_b) {
        bh = (unsigned long long)(~b_h);
        bl = (unsigned long long)(~b_l) + 1;
        if(bl == 0) bh++;
    } else {
        bh = (unsigned long long)b_h;
        bl = (unsigned long long)b_l;
    }
    
    unsigned long long shang_h = 0, shang_l = 0;
    unsigned long long yu_h = 0, yu_l = 0;
    
    for(int i = 0; i < 128; i++) {
        yu_h = (yu_h << 1) | (yu_l >> 63);
        yu_l = (yu_l << 1) | ((i < 64) ? ((ah >> (63-i)) & 1) : ((al >> (127-i)) & 1));
        
        if(yu_h > bh || (yu_h == bh && yu_l >= bl)) {
            unsigned long long jian_l = yu_l - bl;
            unsigned long long jie = (yu_l < bl) ? 1 : 0;
            yu_h = yu_h - bh - jie;
            yu_l = jian_l;
            
            if(i < 64) shang_h |= (1ULL << (63-i));
            else shang_l |= (1ULL << (127-i));
        }
    }
    
    if(fu) {
        unsigned long long bu_l = ~shang_l;
        unsigned long long bu_h = ~shang_h;
        out_low = (long long)(bu_l + 1);
        out_high = (long long)bu_h;
        if((unsigned long long)out_low == 0) out_high++;
    } else {
        out_high = (long long)shang_h;
        out_low = (long long)shang_l;
    }
}

void str_to_int128(string s, long long& h, long long& l) {
    h = 0; l = 0;
    int fu = 0, i = 0;
    if(s[0] == '-') { fu = 1; i = 1; }
    
    for(; i < s.size(); i++) {
        int shu = s[i] - '0';

        unsigned long long uh = (unsigned long long)h;
        unsigned long long ul = (unsigned long long)l;

        __uint128_t val = ((__uint128_t)uh << 64) | ul;
        val = val * 10 + shu;

        h = (long long)(val >> 64);
        l = (long long)(val & 0xFFFFFFFFFFFFFFFF);
    }
    
    if(fu) {
        unsigned long long bu_l = ~(unsigned long long)l;
        unsigned long long bu_h = ~(unsigned long long)h;
        l = (long long)(bu_l + 1);
        h = (long long)bu_h;
        if((unsigned long long)l == 0) h++;
    }
}

void print128(long long h, long long l) {
    if(h == 0 && l == 0) {
        cout << "0";
        return;
    }
    
    bool negative = false;
    unsigned long long uh = (unsigned long long)h;
    unsigned long long ul = (unsigned long long)l;
    
    if(h < 0) {
        negative = true;
        ul = ~ul + 1;
        uh = ~uh;
        if(ul == 0) uh++;
    }
    
    string result;
    while(uh != 0 || ul != 0) {
        unsigned long long remainder = 0;
        unsigned long long new_uh = 0, new_ul = 0;
        
        for(int i = 63; i >= 0; i--) {
            remainder = (remainder << 1) | ((uh >> i) & 1);
            new_uh = (new_uh << 1);
            if(remainder >= 10) {
                remainder -= 10;
                new_uh |= 1;
            }
        }
        
        for(int i = 63; i >= 0; i--) {
            remainder = (remainder << 1) | ((ul >> i) & 1);
            new_ul = (new_ul << 1);
            if(remainder >= 10) {
                remainder -= 10;
                new_ul |= 1;
            }
        }
        
        uh = new_uh;
        ul = new_ul;
        result = char(remainder + '0') + result;
    }
    
    if(negative) cout << "-";
    cout << result;
}

int main() {
    string s1, s2;
    char op;
    
    cin >> s1 >> op >> s2;
    
    long long a_h, a_l, b_h, b_l;
    str_to_int128(s1, a_h, a_l);
    str_to_int128(s2, b_h, b_l);
    
    if(op == '+') add128(a_h, a_l, b_h, b_l);
    else if(op == '-') sub128(a_h, a_l, b_h, b_l);
    else if(op == '*') mul128(a_h, a_l, b_h, b_l);
    else if(op == '/') div128(a_h, a_l, b_h, b_l);
    
    print128(out_high, out_low);
    cout << endl;
    
    return 0;
}
