#pragma once
//https://github.com/Hinakomufu/mufu_lib/blob/main/lib/data_struct/sparse_table.hpp
#include <bits/stdc++.h>
using namespace std;

template<typename M>
struct sparse_table{
    private:
        using T=typename M::T;
        int len;
        int level;
        vector<vector<T>> val;
    public:
        // clang-format off
        sparse_table():len(0),level(0){}
        sparse_table(sparse_table&&)=default;
        sparse_table&operator=(sparse_table&&)=default;
        sparse_table(const sparse_table&)=default;
        sparse_table&operator=(const sparse_table&)=default;
        // clang-format on

        explicit sparse_table(vector<T> const&arr){
            len=static_cast<int>(arr.size());
            level=1;
            while((1LL<<level)<=len) level++;
            val.assign(level,vector<T>(len,M::e()));
            for(int i=0;i<len;i++){val[0][i]=arr[i];}
            for(int k=1;k<level;k++){
                for(int i=0;i+(1<<k)<=len;i++){
                    val[k][i]=M::f(
                        val[k-1][i],
                        val[k-1][i+(1<<(k-1))]
                    );
                }
            }
        }

        explicit sparse_table(int n): sparse_table(vector<T>(n,M::e())){}
        int seg_len() const{return len;}
        int table_size() const{return level;}

        T calc(int const l,int const r) const{
            assert(0<=l&&l<=r&&r<len);
            int k=31-__builtin_clz(r-l+1);
            return M::f(val[k][l],val[k][r-(1<<k)+1]);
        }

        T operator()(int const l,int const r) const{return calc(l,r);}

        T all() const{
            assert(len>0);
            return calc(0,len-1);
        }

        void debug() const{
            for(int i=0;i<len;i++){
                cout<<val[0][i];
                if(i+1<len) cout<<" ";
            }
            cout<<"\n";
        }
};


