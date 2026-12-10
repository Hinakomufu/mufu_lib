#pragma once
//https://github.com/Hinakomufu/mufu_lib/blob/main/lib/monoid/min_max_position(multiple).hpp
#include <bits/stdc++.h>
using namespace std;

template<typename U>
struct Type_position{
    U val;
    int idx;

    Type_position(U const val=0,int const idx=0) : val(val), idx(idx){}

    bool operator<(const Type_position&other) const{
        if(val!=other.val) return val<other.val;
        return idx<other.idx;
    }

    bool operator>(const Type_position&other) const{ return other<*this; }
    bool operator==(const Type_position&other) const{ return val==other.val&&idx==other.idx; }
};

template<typename U>
struct Max_position{
    using T=Type_position<U>;
    static T f(const T&a,const T&b){ return max(a,b); }
    static T e(){ return {numeric_limits<U>::lowest()+1,-1}; }

    static string debug(const T&t,const string&member){
        if(member=="val") return to_string(t.val);
        if(member=="idx") return to_string(t.idx);
        return "";
    }
};

template<typename U>
struct Min_position{
    using T=Type_position<U>;
    static T f(const T&a,const T&b){ return min(a,b); }
    static T e(){ return {numeric_limits<U>::max()-1,-1}; }

    static string debug(const T&t,const string&member){
        if(member=="val") return to_string(t.val);
        if(member=="idx") return to_string(t.idx);
        return "";
    }
};


