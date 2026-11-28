#pragma once
//https://github.com/Hinakomufu/mufu_lib/blob/main/lib/geometry/line_lattice.hpp
#include "line(ax+by=c).hpp"
#include "../math/floor_sum/floor_sum.hpp"
#include "../math/extend_gcd.hpp"

// count (x,y) s.t. lx<=x<=rx, ly<=y<=ry,
// ax+by<=c (a,b>0)
template<class T>
T count_lattice_in_rectangle_under_line(line<T> const&p,T lx,T rx,T ly,T ry){
    return count_lattice_in_rectangle_under_line(p.a,p.b,p.c,lx,rx,ly,ry);
}

// count nonnegative (x,y) s.t. ax+by<=c (a,b>0)
template<class T>
T count_nonnegative_lattice_under_line(line<T> const&p){
    return count_nonnegative_lattice_under_line(p.a,p.b,p.c);
}

// count positive (x,y) s.t. ax+by<=c (a,b>0)
template<class T>
T count_positive_lattice_under_line(line<T> const&p){
    return count_positive_lattice_under_line(p.a,p.b,p.c);
}

// count (x,y) s.t. lx<=x<=rx, ly<=y<=ry,
// ax+by==c (a,b>0)
template<class T>
T count_lattice_in_rectangle_on_line(line<T> const&p,T lx,T rx,T ly,T ry){
    return count_lattice_in_rectangle_on_line(p.a,p.b,p.c,lx,rx,ly,ry);
}

// count nonnegative (x,y) s.t. ax+by==c (a,b>0)
template<class T>
T count_nonnegative_lattice_on_line(line<T> const&p){
    return count_nonnegative_lattice_on_line(p.a,p.b,p.c);
}

// count positive (x,y) s.t. ax+by==c (a,b>0)
template<class T>
T count_positive_lattice_on_line(line<T> const&p){
    return count_positive_lattice_on_line(p.a,p.b,p.c);
}


