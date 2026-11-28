#pragma once
#include <bits/stdc++.h>
using namespace std;

struct random_create{
    using ull=unsigned long long;

    mt19937_64 rng;

    random_create() : rng(chrono::steady_clock::now().time_since_epoch().count()){}

    random_create(ull const s) : rng(s){}

    void set_seed(ull const s){ rng.seed(s); }

    // Generate a random integer in [l,r]
    long get_int(long const l,long const r){
        if(l>r)return get_int(r,l);
        return uniform_int_distribution<long>(l,r)(rng);
    }

    // Generate a random real number in [l,r)
    double get_real(double const l,double const r){
        if(l>r)return get_real(r,l);
        return uniform_real_distribution<double>(l,r)(rng);
    }
};

template<class T>
struct random_choice{
    using ull=unsigned long long;
    const vector<T>&v;
    mt19937_64 rng;

    random_choice(const vector<T>&v): v(v), rng(chrono::steady_clock::now().time_since_epoch().count()){}

    random_choice(const vector<T>&v,ull const seed): v(v), rng(seed){}

    T get(){ // Choose a random element
        assert(!v.empty());
        return v[uniform_int_distribution<size_t>(0,v.size()-1)(rng)];
    }

    vector<T> get(size_t k){ // Choose k random elements
        assert(k<=v.size());
        assert(!v.empty());
        vector<T> res;
        res.reserve(k);
        for(size_t i=0;i<k;i++) res.push_back(get());
        return res;
    }

    // Choose k distinct random elements
    vector<T> get_unique(size_t k){
        assert(k<=v.size());
        if(k==0)return {};
        assert(!v.empty());
        vector<T> res;
        res.reserve(k);
        if(k<=3){
            vector<size_t> used;
            while(used.size()<k){
                size_t i;
                bool duplicate;
                do{
                    i=uniform_int_distribution<size_t>(0,v.size()-1)(rng);
                    duplicate=find(used.begin(),used.end(),i)!=used.end();
                } while(duplicate);
                used.push_back(i);
                res.push_back(v[i]);
            }
            return res;
        }
        if(k<v.size()/1000){
            unordered_set<size_t> used;
            while(res.size()<k){
                size_t i=uniform_int_distribution<size_t>(0,v.size()-1)(rng);
                if(used.insert(i).second)res.push_back(v[i]);
            }
        } else{
            vector<size_t> idx(v.size());
            iota(idx.begin(),idx.end(),0);
            for(size_t i=0;i<k;i++){
                size_t const j=uniform_int_distribution<size_t>(i,v.size()-1)(rng);
                swap(idx[i],idx[j]);
                res.push_back(v[idx[i]]);
            }
        }

        return res;
    }

    // Choose 2 distinct random elements
    pair<T,T> get_unique2(){
        assert(v.size()>=2);
        size_t i=uniform_int_distribution<size_t>(0,v.size()-1)(rng);
        size_t j;
        do{ j=uniform_int_distribution<size_t>(0,v.size()-1)(rng); } while(i==j);
        return {v[i],v[j]};
    }

    // Choose 3 distinct random elements
    array<T,3> get_unique3(){
        assert(v.size()>=3);
        size_t i=uniform_int_distribution<size_t>(0,v.size()-1)(rng);
        size_t j,k;
        do{ j=uniform_int_distribution<size_t>(0,v.size()-1)(rng); } while(i==j);
        do{ k=uniform_int_distribution<size_t>(0,v.size()-1)(rng); } while(i==k||j==k);
        return {v[i],v[j],v[k]};
    }

    void set_seed(ull const seed){ rng.seed(seed); }
};
