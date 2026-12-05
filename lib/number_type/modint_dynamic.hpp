#pragma once
//https://github.com/Hinakomufu/mufu_lib/blob/main/lib/number_type/modint_dynamic.hpp
#include <bits/stdc++.h>
using namespace std;

struct dynamic_modint{
    using ll=long long;
    int v;
    int m;
    static int default_mod;

    static void set_mod(int const mod){
        assert(mod > 1);
        default_mod=mod;
    }

    dynamic_modint(ll x=0) : m(default_mod){
        x%=m;
        if(x<0) x+=m;
        v=static_cast<int>(x);
    }

    dynamic_modint(ll x,int const mod) : m(mod){
        assert(m > 1);
        x%=m;
        if(x<0) x+=m;
        v=static_cast<int>(x);
    }

    operator int() const{ return v; }
    int mod_val() const{ return m; }
    bool is_same_mod(const dynamic_modint&other) const{ return m==other.m; }

    static dynamic_modint raw(int const v,int const mod){
        dynamic_modint x(0,mod);
        x.v=v;
        return x;
    }

    friend istream&operator>>(istream&is,dynamic_modint&x){
        long v;
        is>>v;
        x=dynamic_modint(v,x.m);
        return is;
    }

    friend ostream&operator<<(ostream&os,const dynamic_modint&x){ return os<<x.v; }

    dynamic_modint&operator=(ll x){
        x%=m;
        if(x<0) x+=m;
        v=static_cast<int>(x);
        return *this;
    }

    dynamic_modint operator-() const{ return raw(v==0?0:m-v,m); }

    dynamic_modint operator+(const dynamic_modint&b) const{
        assert(is_same_mod(b));
        long x=static_cast<long>(v)+b.v;
        if(x>=m) x-=m;
        return raw(x,m);
    }

    dynamic_modint operator-(const dynamic_modint&b) const{
        assert(is_same_mod(b));
        long x=static_cast<long>(v)-b.v;
        if(x<0) x+=m;
        return raw(x,m);
    }

    dynamic_modint operator*(const dynamic_modint&b) const{
        assert(is_same_mod(b));
        return raw(1LL*v*b.v%m,m);
    }

    dynamic_modint operator/(const dynamic_modint&b) const{
        assert(is_same_mod(b));
        return *this*b.inv();
    }

    template<class T,enable_if_t<is_integral_v<T>,int> =0>
    dynamic_modint operator+(T x) const{ return *this+dynamic_modint(x,m); }

    template<class T,enable_if_t<is_integral_v<T>,int> =0>
    friend dynamic_modint operator+(T x,const dynamic_modint&a){ return a+x; }

    template<class T,enable_if_t<is_integral_v<T>,int> =0>
    dynamic_modint operator-(T x) const{ return *this-dynamic_modint(x,m); }

    template<class T,enable_if_t<is_integral_v<T>,int> =0>
    friend dynamic_modint operator-(T x,const dynamic_modint&a){ return dynamic_modint(x,a.m)-a; }

    template<class T,enable_if_t<is_integral_v<T>,int> =0>
    dynamic_modint operator*(T x) const{ return *this*dynamic_modint(x,m); }

    template<class T,enable_if_t<is_integral_v<T>,int> =0>
    friend dynamic_modint operator*(T x,const dynamic_modint&a){ return a*x; }

    template<class T,enable_if_t<is_integral_v<T>,int> =0>
    dynamic_modint operator/(T x) const{ return *this/dynamic_modint(x,m); }

    template<class T,enable_if_t<is_integral_v<T>,int> =0>
    friend dynamic_modint operator/(T x,const dynamic_modint&a){ return dynamic_modint(x,a.m)/a; }

    dynamic_modint&operator+=(const dynamic_modint&b){ return *this=*this+b; }
    dynamic_modint&operator-=(const dynamic_modint&b){ return *this=*this-b; }
    dynamic_modint&operator*=(const dynamic_modint&b){ return *this=*this*b; }
    dynamic_modint&operator/=(const dynamic_modint&b){ return *this=*this/b; }

    dynamic_modint pow(long n) const{
        if(n<0) return inv().pow(-n);
        dynamic_modint r(1,m),x(*this,m);
        while(n>0){
            if(n&1) r=r*x;
            x=x*x;
            n>>=1;
        }
        return r;
    }

    dynamic_modint inv() const{
        assert(v != 0);
        return pow(m-2);
    }

    dynamic_modint&operator++(){
        if(++v==m) v=0;
        return *this;
    }

    dynamic_modint operator++(int){
        auto const tmp=*this;
        ++*this;
        return tmp;
    }

    dynamic_modint&operator--(){
        if(v==0) v=m-1;
        else --v;
        return *this;
    }

    dynamic_modint operator--(int){
        auto const tmp=*this;
        --*this;
        return tmp;
    }

    friend bool operator==(const dynamic_modint&a,const dynamic_modint&b){
        assert(a.is_same_mod(b));
        return a.v==b.v;
    }

    friend bool operator!=(const dynamic_modint&a,const dynamic_modint&b){ return !(a==b); }

    template<class T,enable_if_t<is_integral_v<T>,int> =0>
    bool operator==(T x) const{ return v==dynamic_modint(x,m).v; }

    template<class T,enable_if_t<is_integral_v<T>,int> =0>
    bool operator!=(T x) const{ return !(*this==x); }
};

inline int dynamic_modint::default_mod=998244353;


