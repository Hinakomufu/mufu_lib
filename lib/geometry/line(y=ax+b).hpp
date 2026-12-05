#pragma once

#include <bits/stdc++.h>
using namespace std;

struct line_equation{
    private:
        long a,b; // y=ax+b
    public:
        line_equation() : a(0), b(0){}
        line_equation(long const a_,long const b_) : a(a_), b(b_){}

        bool operator<(const line_equation&other) const{
            if((this)->slope()!=other.slope())return (this)->slope()<other.slope();
            return (this)->intercept_y()>other.intercept_y();
        }

        long slope() const{ return a; }
        long intercept_y() const{ return b; }
        long y_val(long const x) const{ return a*x+b; }
        void debug() const{ cout<<a<<" "<<b<<endl; }
};


