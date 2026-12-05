#pragma once
#include <bits/stdc++.h>
using namespace std;

template<class T>
struct run{
    T value;
    long count;
    bool operator==(const run&other) const{ return value==other.value&&count==other.count; }
    bool operator!=(const run&other) const{ return !(*this==other); }
};

template<class T>
struct run_length_vector{
    private:
        vector<run<T>> runs;
        long original_length;
        vector<long> accumulation;

        void build(const vector<T>&v){
            runs.clear();
            accumulation.clear();
            original_length=v.size();

            for(long i=0;i<original_length;){
                long j=i;
                while(j<original_length&&v[i]==v[j]) j++;
                runs.push_back({v[i],j-i});
                accumulation.push_back(j);
                i=j;
            }
        }

    public:
        run_length_vector(): original_length(0){}

        run_length_vector(const vector<T>&v): original_length(0){ build(v); }

        const run<T>&operator[](long const i) const{ return runs[i]; }
        long size() const{ return runs.size(); }
        auto begin() const{ return runs.cbegin(); }
        auto end() const{ return runs.cend(); }

        long run_index(long const i) const{
            if(i<0||i>=original_length) return -1;
            return lower_bound(accumulation.begin(),accumulation.end(),i+1)-accumulation.begin();
        }

        pair<long,long> position(long const i) const{
            long idx=run_index(i);
            if(idx==-1) return {-1,-1};
            long offset=i-(idx==0?0:accumulation[idx-1]);
            return {idx,offset};
        }

        vector<T> values() const{
            vector<T> res;
            res.reserve(runs.size());
            for(const auto&r:runs) res.push_back(r.value);
            return res;
        }

        void debug() const{
            for(const auto&r:runs)cout<<r.value<<' '<<to_string(r.count)<<' ';
            cout<<'\n';
        }
};


