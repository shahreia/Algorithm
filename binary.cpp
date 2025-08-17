#include<iostream>
#include<vector>
using namespace std;
 int binary(vector<int>arr,int tar){
    int st=0,end=arr.size()-1;
    while(st<=end){
        int mid=st+(end-st)/2;
        if(tar>arr[mid]){
        st=mid+1;}
        else if(tar<arr[mid]){
        end=mid-1;}
        else{
            return mid;
        }

    }
    return -1;
 }
 int main(){
    // int temp1[] = {-1, 0, 3, 4, 5, 9, 12};
    // vector<int> arr1(temp1, temp1 + sizeof(temp1)/sizeof(int));

    vector<int> arr1={-1,0,3,4,5,9,12};
    int tar1=12;
cout<<binary(arr1,tar1)<<endl;
    vector<int> arr2={-1,0,3,5,9,12};
    int tar2=0;
    //cout<<binary(arr2,tar2);
    
    return 0;
 }