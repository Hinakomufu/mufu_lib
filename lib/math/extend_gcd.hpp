#pragma once

#include "div_mod_floor.hpp"

template<class T>
// returns gcd(a,b) and finds x,y such that ax+by=gcd(a,b)
T extend_gcd(T a,T b,T&x,T&y){
    if(b==0){
        x=1;
        y=0;
        return a;
    }
    T p,q;
    T g=extend_gcd(b,a%b,p,q);
    x=q;
    y=p-(a/b)*q;
    return g;
}

template<class T>
// count (x,y) s.t. lx<=x<=rx, ly<=y<=ry, ax+by==c (a,b>0)
T count_lattice_in_rectangle_on_line(T a,T b,T c,T lx,T rx,T ly,T ry){
    if(lx>rx||ly>ry) return 0;
    if(a==0&&b==0){
        if(c!=0) return 0;
        return (rx-lx+1)*(ry-ly+1);
    }
    T x0,y0;
    T g=extend_gcd(a,b,x0,y0);
    if(c%g!=0) return 0;
    x0*=c/g;
    y0*=c/g;
    T dx=b/g;
    T dy=-a/g;
    T l=div_ceil(lx-x0,dx);
    T r=div_floor(rx-x0,dx);
    T ly1=div_ceil(ry-y0,dy);
    T ry1=div_floor(ly-y0,dy);
    l=max(l,ly1);
    r=min(r,ry1);
    return max(T(0),r-l+1);
}

template<class T>
// count nonnegative (x,y) s.t. ax+by==c (a,b>0)
T count_nonnegative_lattice_on_line(T a,T b,T c){
    return count_lattice_in_rectangle_on_line(a,b,c,T(0),c/a,T(0),c/b);
}

template<class T>
// count positive (x,y) s.t. ax+by==c (a,b>0)
T count_positive_lattice_on_line(T a,T b,T c){
    return count_lattice_in_rectangle_on_line(a,b,c,T(1),c/a,T(1),c/b);
}


