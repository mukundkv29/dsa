#include <iostream>
#include <vector>

// #define PRINT_SGT

std::vector<long> sgt;

void build(std::vector<int>& a, int ind, int l, int r) {
    if(l==r) {
        sgt[ind]=a[l];
        return ;
    }
    int m = (l+r)/2;
    build(a, 2*ind, l, m);
    build(a, 2*ind+1,  m+1, r);
    sgt[ind] = sgt[2*ind]+sgt[2*ind+1];
    return;
}

int sumQuery(int left, int right, int ind, int leftRange, int rightRange) {

    if(left==leftRange && right==rightRange) {
        return sgt[ind];
    }
    int mid = (leftRange+rightRange)/2;
    if(right<=mid) {
        return sumQuery(left, right, 2*ind, leftRange, mid);
    }
    if(left>mid) {
        return sumQuery(left, right, 2*ind+1, mid+1, right);
    }

    return
        sumQuery(left, mid, 2*ind, leftRange, mid) +
        sumQuery(mid+1, right, 2*ind+1, mid+1, rightRange);
}

void updateQuery(int pos, int newVal, int ind, int leftRange, int rightRange) {
    if(leftRange == rightRange) {
        sgt[ind] = newVal;
        return ;
    }
    int mid = (leftRange+rightRange)/2;
    if(pos<=mid)  {
        updateQuery(pos, newVal, 2*ind, leftRange, mid);
    } else {
        updateQuery(pos, newVal, 2*ind+1, mid+1, rightRange);
    }
    sgt[ind] = sgt[2*ind] + sgt[2*ind+1];
}

int main() {
    int n;
    std::cin>>n;
    std::vector<int> a(n);
    for(int &i: a) std::cin>>i;

    sgt.resize(4*n, 0);

    build(a, 1, 0, n-1);

    #ifdef PRINT_SGT
    for(int i=1;i<sgt.size();i++) {
        std::cout<< sgt[i] <<" ";
        if(__builtin_popcount(i+1) == 1) std::cout<<std::endl;
    }
    std::cout<<"-------\n";
    #endif

    int q;
    std::cin>>q;
    while(q--) {
        int type;
        std::cin>>type;
        if(type==1) {
            // sumQuery
            int left, right;
            std::cin>>left>>right;
            std::cout <<sumQuery(left, right, 1, 0, n-1) <<std::endl;
        }
        else {
            int pos, newVal;
            std::cin>>pos>>newVal;
            updateQuery(pos, newVal, 1, 0, n-1);
        }
    }
    return 0;
}