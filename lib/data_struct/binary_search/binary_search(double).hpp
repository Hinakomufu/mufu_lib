#pragma once
#include <bits/stdc++.h>
using namespace std;

// true -> false
// ...,true,true,[true],false,false,...
template<class T,class F>
T dbs_tf(F&&f,T const left,T const right,T const left_false,T const right_true,T const accuracy){
    T l=left;
    T r=right;
    if(!f(l))return left_false; // check when f(l)=false
    if(f(r))return right_true;  // check when f(r)=true
    while(r-l>accuracy){
        T const m=l+(r-l)/2;
        if(f(m)) l=m;
        else r=m;
    }
    return l;
}

// false -> true
// ...,false,false,[true],true,true...
template<class T,class F>
T dbs_ft(F&&f,T const left,T const right,T const left_true,T const right_false,T const accuracy){
    T l=left;
    T r=right;
    if(f(l))return left_true;    // check when f(l)=false
    if(!f(r))return right_false; // check when f(r)=true
    while(r-l>accuracy){
        T const m=l+(r-l)/2;
        if(f(m)) r=m;
        else l=m;
    }
    return r;
}


