#pragma once
#include "primes.hpp"
using namespace std;

struct number_theory:primes{
    private:
        long limit;
        vector<long> mobius_table;  // 1-n
        vector<long> totient_table; // 1-n

    public:
        explicit number_theory(long const n): primes(n), limit(n){
            if(limit<1)return;
            mobius_table.assign(limit+1,1);
            totient_table.resize(limit+1);
            for(long i=0;i<=limit;i++)totient_table[i]=i;
            for(long const p:small_primes(limit)){
                for(long x=p;x<=limit;x+=p){
                    mobius_table[x]=-mobius_table[x];
                    totient_table[x]-=totient_table[x]/p;
                }
                if(p<=limit/p){
                    long const p2=p*p;
                    for(long x=p2;x<=limit;x+=p2)mobius_table[x]=0;
                }
            }
        }

        long mobius(long const x) const{
            if(x<1||x>limit)return 0;
            return mobius_table[x];
        }

        long totient(long const x) const{
            if(x<1||x>limit)return 0;
            return totient_table[x];
        }
};


