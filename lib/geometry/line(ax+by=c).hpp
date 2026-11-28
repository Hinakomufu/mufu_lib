#pragma once
//https://github.com/Hinakomufu/mufu_lib/blob/main/lib/geometry/line(ax%2Bby%3Dc).hpp
#include <bits/stdc++.h>
using namespace std;

template<class T>
struct line{
    public:
        T a,b,c; // ax+by=c , y =(-a/b)x+(c/b)

        line(): a(T(0)), b(T(1)), c(T(0)){}

        line(T const a_,T const b_,T const c_) : a(a_), b(b_), c(c_){
            assert(a_!=T(0)||b_!=T(0));
            T g=gcd(gcd(abs(a),abs(b)),abs(c));
            if(g!=T(0)){
                a/=g;
                b/=g;
                c/=g;
            }
            if(b<T(0)||(b==T(0)&&a<T(0))){
                a=-a;
                b=-b;
                c=-c;
            }
        }

        line(pair<T,T> const&p1,pair<T,T> const&p2): line(
            p1.second-p2.second,
            p2.first-p1.first,
            (p1.second-p2.second)*p1.first+(p2.first-p1.first)*p1.second
        ){
            assert(p1!=p2);
        }

        line(pair<pair<T,T>,pair<T,T>> const&p): line(p.first,p.second){}

        bool operator==(const line&other) const{ return a==other.a&&b==other.b&&c==other.c; }
        bool operator!=(const line&other) const{ return !(*this==other); }

        bool operator<(const line&other) const{
            if(b==T(0)||other.b==T(0)){
                if(b==T(0)&&other.b==T(0))return a>other.a;
                return b!=T(0);
            }
            __int128 const lhs=-static_cast<__int128>(a)*other.b;
            __int128 const rhs=-static_cast<__int128>(other.a)*b;
            if(lhs!=rhs)return lhs<rhs;
            return c>other.c;
        }

        bool operator>(const line&other) const{ return other<*this; }
        bool operator<=(const line&other) const{ return !(other<*this); }
        bool operator>=(const line&other) const{ return !(*this<other); }
        bool contains(T const&x,T const&y) const{ return static_cast<__int128>(a)*x+static_cast<__int128>(b)*y==c; }
        bool contains(pair<T,T> const&p) const{ return contains(p.first,p.second); }

        static line perpendicular_bisector(T const&x1,T const&y1,T const&x2,T const&y2){
            T const dx=x2-x1;
            T const dy=y2-y1;
            T const a=T(2)*dx;
            T const b=T(2)*dy;
            T const c=dx*(x1+x2)+dy*(y1+y2);
            return line(a,b,c);
        }

        bool is_parallel(const line&other) const{
            return static_cast<__int128>(a)*other.b==static_cast<__int128>(b)*other.a;
        }

        bool is_perpendicular(const line&other) const{
            return static_cast<__int128>(a)*other.a+static_cast<__int128>(b)*other.b==0;
        }

        bool has_intersection(const line&other) const{
            if(*this==other) return true;
            return !is_parallel(other);
        }

        void debug() const{ cout<<a<<" "<<b<<" "<<c<<endl; }
        void debug_equal_zero() const{ cout<<a<<" "<<b<<" "<<-c<<endl; }
        tuple<T,T,T> coefficient() const{ return {a,b,c}; }
};


