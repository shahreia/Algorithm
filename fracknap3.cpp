#include<bits/stdc++.h>
using namespace std;
bool cmp(pair<double,double> a,pair<double,double> b){
    return a.first>b.first;
}
int main(){
    int n, w;
    cin>>n>>w;
    vector<pair<double,double>>v(n);
    for(int i=0;i<n;i++){
        double value,weight;
        cin>>value>>weight;
        v[i].first=value/weight;
        v[i].second=weight;
    
    }
    sort(v.begin(),v.end(),cmp);
    double totalvalue=0;
    for(int i=0;i<n;i++){
        if(w>=v[i].second){
        totalvalue+=v[i].first*v[i].second;
        w-=v[i].second;
        }
        else{
        totalvalue+=w*v[i].first;
        break;
    }
    }
    cout<<fixed<<setprecision(8)<<totalvalue<<endl;
    return 0;
    
}
