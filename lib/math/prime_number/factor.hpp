#pragma once
#include <bits/stdc++.h>
#include "number_theory.hpp"
using namespace std;

struct factor{
    private:
        struct pr{
            long prime;
            long exponent;
            pr(long const p,long const e): prime(p), exponent(e){}

            auto operator<=>(pr const&) const = default;
        };

        vector<pr> pr_vec;
        mutable vector<long> f_divisors;
        mutable vector<long> f_mobius;
        mutable bool divs_ready=false;

        void normalize(){
            sort(pr_vec.begin(),pr_vec.end(),[](auto const&a,auto const&b){ return a.prime<b.prime; });
            vector<pr> nv;
            for(auto const&p:pr_vec){
                if(!nv.empty()&&nv.back().prime==p.prime)nv.back().exponent+=p.exponent;
                else nv.push_back(p);
            }
            pr_vec.swap(nv);
            divs_ready=false;
        }

        void calc_divisors() const{
            vector<pair<long,long>> res;
            auto dfs=[&](auto&&self,long const idx,long cur,long mu)->void{
                if(idx==static_cast<long>(pr_vec.size())){
                    res.emplace_back(cur,mu);
                    return;
                }
                auto [p,e]=pr_vec[idx];
                long v=1;
                for(long i=0;i<=e;i++){
                    long next_mu=(i==0?mu:(i==1?-mu:0));
                    self(self,idx+1,cur*v,next_mu);
                    v*=p;
                }
            };

            dfs(dfs,0,1,1);
            sort(res.begin(),res.end());
            f_divisors.clear();
            f_mobius.clear();
            for(auto [d,m]:res){
                f_divisors.push_back(d);
                f_mobius.push_back(m);
            }
            divs_ready=true;
        }

    public:
        factor() = default;

        explicit factor(long const x,const primes&prm){
            if(x>1){
                auto const v=prm.factorize(x);
                for(long p:v){
                    if(!pr_vec.empty()&&pr_vec.back().prime==p)pr_vec.back().exponent++;
                    else pr_vec.emplace_back(p,1);
                }
            }
        }

        factor(long x);
        vector<pr>::const_iterator begin() const{ return pr_vec.begin(); }
        vector<pr>::const_iterator end() const{ return pr_vec.end(); }

        friend istream& operator>>(istream&is,factor&f);

        void print() const{
            long const n=pr_vec.size();
            for(long i=0;i<n;i++)cout<<pr_vec[i].prime<<'^'<<pr_vec[i].exponent<<(i==n-1?"\n":" ");
            if(n==0)cout<<'\n';
        }

        vector<long> prime_values(bool const unique_only=false) const{
            vector<long> res;
            for(auto const&t:pr_vec){
                for(long i=0;i<(unique_only?1:t.exponent);i++)res.push_back(t.prime);
            }
            return res;
        }

        vector<long> divisor_values(bool const unique_only=false) const{
            if(!divs_ready)calc_divisors();
            if(!unique_only)return f_divisors;
            vector<long> res;
            for(size_t i=0;i<f_divisors.size();i++){ if(f_mobius[i]!=0)res.push_back(f_divisors[i]); }
            return res;
        }

        long prime_count() const{ return static_cast<long>(pr_vec.size()); }

        long divisor_count() const{
            long res=1;
            for(auto const&t:pr_vec)res*=t.exponent+1;
            return res;
        }

        long divisor_sum() const{
            long res=1;
            for(auto const&t:pr_vec){
                long const p=t.prime;
                long const e=t.exponent;
                long pw=1;
                long sum=1;
                for(long i=0;i<e;i++){
                    pw*=p;
                    sum+=pw;
                }
                res*=sum;
            }
            return res;
        }

        factor square_free() const{
            factor r=*this;
            for(auto&t:r.pr_vec)t.exponent=1;
            r.divs_ready=false;
            return r;
        }

        bool is_square_free() const{
            for(auto const&t:pr_vec)if(t.exponent>1)return false;
            return true;
        }

        vector<long> mobius_values(bool const unique_only=false) const{
            if(!divs_ready)calc_divisors();
            if(!unique_only)return f_mobius;
            vector<long> res;
            for(long m:f_mobius)if(m!=0)res.push_back(m);
            return res;
        }

        long mobius() const{
            if(!is_square_free())return 0;
            return (pr_vec.size()%2?-1:1);
        }

        long totient() const{
            long res=val<long>();
            for(auto const&t:pr_vec)res-=res/t.prime;
            return res;
        }

        bool is_nth_power(long const n) const{
            if(n<=0)return false;
            for(auto const&t:pr_vec)if(t.exponent%n!=0)return false;
            return true;
        }

        template<class T=long>
        T floor_i_root(int const i) const{
            if(i<=0)return -1;
            T n;
            if constexpr(std::is_same_v<T,long>){
                long tmp=val<long>();
                if(tmp<0)return -1;
                n=tmp;
            } else n=val<T>();

            auto ok=[&](T const&x){
                T v=1;
                for(int k=0;k<i;k++){
                    if constexpr(std::is_same_v<T,long>){if(x!=0&&v>n/x)return false;}
                    v*=x;
                }
                return v<=n;
            };
            T l=1,r=n,ans=1;
            while(l<=r){
                T m=l+(r-l)/2;
                if(ok(m)){
                    ans=m;
                    l=m+1;
                } else r=m-1;
            }

            return ans;
        }

        factor lcm_with(factor const&other) const{
            factor r;
            size_t i=0,j=0;
            while(i<pr_vec.size()||j<other.pr_vec.size()){
                if(j==other.pr_vec.size()||(i<pr_vec.size()&&pr_vec[i].prime<other.pr_vec[j].prime)){
                    r.pr_vec.push_back(pr_vec[i++]);
                } else if(i==pr_vec.size()||pr_vec[i].prime>other.pr_vec[j].prime){
                    r.pr_vec.push_back(other.pr_vec[j++]);
                } else{
                    r.pr_vec.emplace_back(pr_vec[i].prime,max(pr_vec[i].exponent,other.pr_vec[j].exponent));
                    i++,j++;
                }
            }
            return r;
        }

        factor gcd_with(factor const&other) const{
            factor r;
            size_t i=0,j=0;
            while(i<pr_vec.size()&&j<other.pr_vec.size()){
                if(pr_vec[i].prime<other.pr_vec[j].prime)i++;
                else if(pr_vec[i].prime>other.pr_vec[j].prime)j++;
                else{
                    r.pr_vec.emplace_back(pr_vec[i].prime,min(pr_vec[i].exponent,other.pr_vec[j].exponent));
                    i++,j++;
                }
            }
            return r;
        }

        template<class T=long>
        T val() const{
            T res=1;
            for(auto const&t:pr_vec){
                T base=T(t.prime);
                long e=t.exponent;
                if constexpr(requires(T x) { x.pow(1L); })res*=base.pow(e);
                else{
                    while(e>0){
                        if(e&1)res*=base;
                        e>>=1;
                        if(e)base*=base;
                    }
                }
            }
            return res;
        }

        factor operator*(factor const&other) const{
            factor r=*this;
            r.pr_vec.insert(r.pr_vec.end(),other.pr_vec.begin(),other.pr_vec.end());
            r.normalize();
            return r;
        }

        factor&operator*=(factor const&other){ return *this=(*this)*other; }

        factor operator/(factor const&other) const{
            factor r=*this;
            for(auto const&t:other.pr_vec)r.pr_vec.emplace_back(t.prime,-t.exponent);
            r.normalize();
            return r;
        }

        factor&operator/=(factor const&other){return *this=(*this)/other;}

        factor pow(long const n) const{
            assert(n>=0);
            factor r=*this;
            for(auto&t:r.pr_vec)t.exponent*=n;
            r.divs_ready=false;
            return r;
        }

        friend struct primes;
};

inline number_theory prm(1e6);

inline istream& operator>>(istream&is,factor&f){
    long n;
    if(is>>n) f=factor(n,prm);
    return is;
}

inline factor::factor(long const x){
    if(x>1)*this=factor(x,prm);
}

inline factor fc(long const x,long const n=1){return factor(x,prm).pow(n);}


