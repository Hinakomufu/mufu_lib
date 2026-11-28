#pragma once
#include <bits/stdc++.h>
using namespace std;

struct primes{
    private:
        long limit;               // n
        vector<long> prime_table; // 0-n
        vector<long> spf_table;   // 0-n (smallest prime factor)
    public:
        explicit primes(long const n){
            limit=n;
            if(limit<1L)return;
            spf_table.assign(limit+1L,0);
            spf_table[1]=1;
            for(long i=2;i<=limit;i++){
                if(spf_table[i]==0){
                    spf_table[i]=i;
                    prime_table.push_back(i);
                }
                for(long const p:prime_table){
                    if(p>spf_table[i]||p>limit/i)break;
                    spf_table[p*i]=p;
                }
            }
        }

        // true->prime
        bool judge(long const x) const{ // 0-n^2
            if(x<=1L)return false;
            if(x<=limit)return spf_table[x]==x;
            if(x>limit*limit)return false;
            for(long const p:prime_table){
                if(p>x/p)break;
                if(x%p==0)return false;
            }
            return true;
        }

        long spf(long const x) const{
            if(x<2||x>limit)return 0;
            return spf_table[x];
        }

        vector<bool> sieve_judge(long const l,long const r) const{
            if(l>r) return {};
            long const L=max(2L,l);
            if(r>limit*limit) return {};
            if(L>r) return {};
            long const len=r-L+1;
            vector<bool> res(len,true);
            for(long const p:prime_table){
                if(p>r/p) break;
                long const p2=p*p;
                long const start=max(p2,((L+p-1)/p)*p);
                for(long j=start;j<=r;j+=p)res[j-L]=false;
            }
            return res;
        }

        long sieve_count(long const l,long const r) const{
            long res=0;
            vector<bool> v=sieve_judge(l,r);
            for(bool const b:v)res+=b;
            return res;
        }

        vector<long> small_primes(long const bound) const{
            if(limit<bound) return prime_table;
            vector<long> res;
            for(long const p:prime_table){
                if(p>bound) break;
                res.push_back(p);
            }
            return res;
        }

        vector<long> factorize(long x) const{
            vector<long> res;
            if(x<1)return res;
            while(x>1){
                long p=0;
                if(x<=limit){p=spf_table[x];
                } else{
                    for(long const q:prime_table){
                        if(q>x/q)break;
                        if(x%q==0){
                            p=q;
                            break;
                        }
                    }
                }
                if(p==0){
                    res.push_back(x);
                    break;
                }
                res.push_back(p);
                x/=p;
            }
            return res;
        }

        vector<long> distinct_factorize(long x) const{
            vector<long> res;
            if(x<1||x>limit)return res;
            while(x>1){
                long const p=spf_table[x];
                res.push_back(p);
                while(x%p==0)x/=p;
            }
            return res;
        }

        vector<long> divisors(long const x) const{
            vector<long> res;
            if(x<1||x>limit)return res;
            res.push_back(1);
            for(long const p:distinct_factorize(x)){
                long const sz=res.size();
                long pow=1;
                for(long tmp=x;tmp%p==0;tmp/=p){
                    pow*=p;
                    for(long i=0;i<sz;i++)res.push_back(res[i]*pow);
                }
            }
            sort(res.begin(),res.end());
            return res;
        }

        long factorize_count(long const x) const{ return factorize(x).size(); }
        long distinct_factorize_count(long const x) const{ return distinct_factorize(x).size(); }
        long divisor_count(long const x) const{ return divisors(x).size(); }

        long divisor_sum(long const x) const{
            long res=0;
            for(long const d:divisors(x))res+=d;
            return res;
        }
};


