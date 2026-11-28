#pragma once
//https://github.com/Hinakomufu/mufu_lib/blob/main/lib/math/div_mod_floor.hpp

// floor(p/q)
template<class T>
T div_floor(T p,T q){
    if(q<T(0)){
        p=-p;
        q=-q;
    }
    if(p>=T(0)) return p/q;
    return -((-p+q-T(1))/q);
}

// ceil(p/q)
template<class T>
T div_ceil(T p,T q){ return -div_floor(-p,q); }

// floor_mod(p,q)
template<class T>
T mod_floor(T p,T q){
    if(q<T(0)) q=-q;
    T r=p%q;
    if(r<T(0)) r+=q;
    return r;
}

// ceil_mod(p,q)
template<class T>
T mod_ceil(T p,T q){
    if(q<T(0)) q=-q;
    T r=p%q;
    if(r>T(0)) r-=q;
    return r;
}


