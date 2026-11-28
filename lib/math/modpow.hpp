#pragma once
//https://github.com/Hinakomufu/mufu_lib/blob/main/lib/math/modpow.hpp

template<class T>
T modpow(T a,T b,T m){ // mod m of a^b
    if(m<=T(1))return T(0);
    T x=1;
    while(b>T(0)){
        if(b&T(1)) x=(x*a)%m;
        a=(a*a)%m;
        b>>=T(1);
    }
    return x;
}

template<class T>
T geometric_sum(T n,T x,T m){ // mod of (sum of x^i [0,n])
    if(m<=T(1)) return T(0);
    if(n<T(0)) return T(0);

    T len=n+1;
    T s=0,q=1,bs=1,bp=x%m;

    while(len>T(0)){
        if(len&T(1)){
            s=(s+q*bs)%m;
            q=q*bp%m;
        }
        bs=bs*(1+bp)%m;
        bp=bp*bp%m;
        len>>=1;
    }
    return s;
}


