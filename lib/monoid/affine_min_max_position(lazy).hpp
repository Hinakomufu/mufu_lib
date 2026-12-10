#pragma once
//https://github.com/Hinakomufu/mufu_lib/blob/main/lib/monoid/affine_min_max_position(lazy).hpp
#include <bits/stdc++.h>
using namespace std;

// mul>=0 only

template<typename U>
struct Type{
    U val;
    int idx;

    Type(U const val_=U{},int const idx_=-1): val(val_),idx(idx_){}
};

template<typename U>
struct Func{
    U mul; // mul>=0 only
    U add;

    static constexpr Func id(){return {1,0};}

    bool operator==(Func const&other) const{
        return mul==other.mul&&add==other.add;
    }

    bool operator!=(Func const&other) const{
        return !(*this==other);
    }
};


template<typename U>
struct Max_position{
    using T=::Type<U>;
    using F=::Func<U>;

    // merge 2 segments
    // ta(left),tb(right)
    // change depending on what to compute (sum,min,xor...)
    static T f(const T&ta,const T&tb){
        if(ta.val!=tb.val) return ta.val>tb.val?ta:tb;
        return ta.idx<tb.idx?ta:tb;
    }

    static T e(){return {numeric_limits<U>::lowest(),-1};}

    // apply operation f to segments, f(t)
    static T ap(const F&ff,const T&tt){
        return {ff.mul*tt.val+ff.add};
    }

    // y=f(x) -> z=g(y), z=g(f(x))
    // left first, right next
    static F cmp(const F&ff,const F&fg){
        return {
        fg.mul*ff.mul,
        fg.mul*ff.add+fg.add
        };
    }

    static F id(){ return F::id(); }

    static string debug(const T&t,const string&member){
        if(member=="val") return to_string(t.val);
        if(member=="idx") return to_string(t.idx);
        return "";
    }
};

template<typename U>
struct Min_position{
    using T=::Type<U>;
    using F=::Func<U>;

    // merge 2 segments
    // ta(left),tb(right)
    // change depending on what to compute (sum,min,xor...)
    static T f(const T&ta,const T&tb){
        if(ta.val!=tb.val) return ta.val<tb.val?ta:tb;
        return ta.idx<tb.idx?ta:tb;
    }

    static T e(){ return numeric_limits<U>::max(); }

    // apply operation f to segments, f(t)
    static T ap(const F&ff,const T&tt){
        return {ff.mul*tt.val+ff.add};
    }

    // y=f(x) -> z=g(y), z=g(f(x))
    // left first, right next
    static F cmp(const F&ff,const F&fg){
        return {
        fg.mul*ff.mul,
        fg.mul*ff.add+fg.add
        };
    }

    static F id(){ return F::id(); }

    static string debug(const T&t,const string&member){
        if(member=="val") return to_string(t.val);
        if(member=="idx") return to_string(t.idx);
        return "";
    }
};


