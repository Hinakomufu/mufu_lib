#pragma once
//https://github.com/Hinakomufu/mufu_lib/blob/main/lib/string/run_length.hpp
#include <bits/stdc++.h>
using namespace std;

struct run{
    char letter;
    long count;
    bool operator==(const run&other) const{ return letter==other.letter&&count==other.count; }
    bool operator!=(const run&other) const{ return !(*this==other); }
};

struct run_length{
    private:
        vector<run> runs;
        long original_length;
        vector<long> accumulation;

        void build(const string&s){
            runs.clear();
            accumulation.clear();
            original_length=s.size();
            for(long i=0;i<original_length;){
                long j=i;
                while(j<original_length&&s[i]==s[j]) j++;
                runs.push_back({s[i],j-i});
                accumulation.push_back(j);
                i=j;
            }
        }

        void build_encoded(const string&s){
            runs.clear();
            accumulation.clear();
            original_length=0;
            long const n=s.size();
            for(long i=0;i<n;){
                char const c=s[i++];
                long count=0;
                while(i<n&&isdigit(static_cast<unsigned char>(s[i]))){
                    count=count*10+(s[i]-'0');
                    i++;
                }
                if(count==0) continue;
                runs.push_back({c,count});
                original_length+=count;
                accumulation.push_back(original_length);
            }
        }

    public:
        run_length(): original_length(0){}

        run_length(const string&s,bool const encoded=false): original_length(0){
            if(!encoded)build(s);
            else build_encoded(s);
        }

        friend istream&operator>>(istream&is,run_length&r){
            string s;
            if(is>>s) r.build(s);
            return is;
        }

        const run&operator[](long const i) const{ return runs[i]; }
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

        string str() const{
            if(original_length>1000000) return "";
            string res;
            res.reserve(original_length);
            for(const auto&r:runs){ res.append(r.count,r.letter); }
            return res;
        }

        string letters() const{
            string res;
            for(const auto&r:runs)res+=r.letter;
            return res;
        }

        string encode() const{
            string res;
            for(const auto&r:runs){
                res+=r.letter;
                res+=to_string(r.count);
            }
            return res;
        }

        void debug() const{
            for(const auto&r:runs)cout<<r.letter<<' '<<to_string(r.count)<<' ';
            cout<<'\n';
        }
};
