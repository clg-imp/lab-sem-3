#include <bits/stdc++.h>
using namespace std ; 

void bubble_sort (){
    long long comparison = 0 , swaps = 0 ; 
    for(int i=0;i<n-1;i++){
        bool s = false ; 
        for(int j=0;j<n-i-1;j++){
            comparison++;
            if(a[j]>a[j+1]){
                swap(a[j],a[j+1]);
                swaps++;
                s = true ;
            }
        }
        if(!s) break ; 
    }
}

void selection_sort(){
    long comp = 0 , swp = 0 ; 
    for(int i=0;i<n-1;i++){
        int mInd = i ; 
        for(int j=i+1;j<n;j++){
            comp++;
            if(a[j]<a[mInd]) mInd = j ; 
        }
        if (mInd!=i){
            swap(a[i],a[mInd]);
            swp++;
        }
        cout << "Pass " << i+1 << ": " ; 
        for(int i=0;i<a.size();i++) cout << a[i] << " ";
    }
}

void insertion_sort(){
    for(int i=1;i<n;i++){
        int key = a[i];
        int j = i-1 ; 
        while(j>=0){
            cmp++;
            if(a[j]>key){
                a[j+1]=a[j];
                shifts++;
                j--;
            }else break ;
        }
        a[j+1] = key ;
        cout << "Pass " << i << ": " ; 
        for(int i=0;i<n;i++) cout << a[i] << " " ;
    }
}


void mergeArrays(vector<int>& a,int l,intm,int r,long& comp){
    int n1 = m-l + 1 ; 
    int n2 = r-m ; 
    vector<int> L(n1),R(n2);
    for(int i=0;i<n1;i++) L[i] = a[l+i];
    for (int i=0;i<n2;i++) R[i] = a[m+1+i];
    int i=0,j=0,k = l ; 
    while(i<n1 && j<n2){
        comp++;
        if(L[i]<=R[i]) a[k++] =L[i++];
        else a[k++] = R[j++];
    }
    while(i<n1) a[k++] = L[i++];
    while(j<n2) a[k++] = R[j++];
}

void mergeSort(vector<int>& a,int l,int r, long long comp){
    if(l>=r) return ;
    int m = l + (h-l)/2;
    mergeSort(a,l,m,comp);
    mergeSort(a,m+1,r,comp);
    mergeArrays(a,l,m.r,comp);
}

vector<int> gavgcase(int n,mt19937& rnd){
    vector<int> a(n);
    iota(a.begin(),a.end(),1);
    shuffle(a.begin(),a.end(),rnd);
    return a;
}
void gwrstcase(vector<int>& a,int l,int r){
    if(l>=r) return ; 
    int m = l + (h-l)/2;
    int n = r-l+1;
    vector<int> temp(n);
    for(int i=0;i<n;i++) temp[i] = a[l+i];
    int idx = l ; 
    for(int i=0;i<n;i+=2) a[idx++] = temp[i];
    for(int i=1;i<n;i+=2) a[idx++] = temp[i];
    gwrstcase(a,l,m);
    gwrstcase(a,m+1,r);
}

//QUICK SORT

int lomutoPartition(vector<int>& a,int l,int h, long& c){
    int p = a[h];
    int i = l-1 ; 
    for(int j=l;j<h;j++){
        c++;
        if(a[j],=p){
            i++;
            swap(a[i],a[j]);
        }
    }
    swap(a[i+1],a[h]);
    return i+1 ;
}
void quickSort(vector<int>& a,int l,int h,long& c){
    while(l<h){
        int p= lomutoPartition(a,l,h,c);
        if(p-l<h-p){
            quickSort(a,l,p-1,c);
            l=p+1;
        }else{
            quickSort(a,p+1,h,c);
            h=p-1;
        }
    }
}

//COUNTING SORT

void countingSort(vector<int>& a){
    int n=a.size();
    if(n<=1) return ;
    int mi_v = *min_element(a.begin(),a.end());
    int mx_v = *max_element(a.begin(),a.end());
    int rng = mx_v-mi_v+1 ; 
    vector<int> cnt(rng,0);
    vector<int> op(n);
    for(int x:a) cnt[x-mi_v]++;
    for(int i=1;i<rng;i++) cnt[i]+=cnt[i-1];
    for(int i=n-1;i>=0;i--){
        int s = a[i]-mi_v;
        op[cnt[s]-1] = a[i];
        cnt[s]--;
    }
    a=move(op);
}

//Radix Sort 
int radixSort(vector<int>& a){
     
}


void bucket_sort(vector<double>& a){
    int n = a.size();
    if(n<=1)return ; 
    double mi = *min_element(a.begin(),a.end());
    double mx = *max_element(a.begin(),a.end());
    if(mx==mi)return;
    int n_b = n ; 
    vector<vector<double>> buck(n_b);
    double rng = mx - mi ; 
    for(double x:a){
        int idx = ((x-mi)/rng * (n_b-1));
        buck[idx].push_back(x);
    }
    int pos = 0 ; 
    fpr (auto& b : buck){
        if(b.size()<=32){
            for(int i=1;i<b.size();i++){
                double k = b[i];
                int j=i-1;
                while(j>=0 && b[i]>k){
                    b[j+1]=b[j];
                    j--;
                }
                b[j+1]=k;
            }
        }else sort(b.begin(),b.end());
        for(double v:b) a[pos++] = v ; 
    }
}

 void j_seq(){
    struct job{
        string id ;
        int deadline;
        int profit ;
    }
    vector<job> j(n);
    int mdl = 0 ;
    for(int i=0;i<n;i++{
        //Enter the above 
        mdl = max(mdl,j[i].deadline);
    } 

    sort(j.begin(),j.end(),[](const job& a, const job& b){
        return a.profit>b.profit;
    })

    int slotscnt = min(n,mdl);
    vector<string> slot(slotscnt+1,"");
    int tp = 0 ,schcnt = 0;
    for(const auto& jo : j){
        for(int t=min(slotscnt,jo.deadline);t>=1;t--){
            if(slot[t].empty()){
                slot[t]=jo.id;
                tp +=j.profit;
                schcnt++;
                break;
            }
        }
    }
    for(int t=1;t<=slotscnt;t++){
        if(!slot[y].empty()) cout << slot[t] << " ";
    }
 }

 void knap_g(){
    struct Item{
        int id;
        double w;
        double p;
        double r;
    }

    vector<Item> it(n);
    for(int i=0;i<n;i++){
        it[i].id = i+1 ;
        //Input
        it[i].ratio = it[i].p/it[i].w; 
    }

    int W ;
    //Enter w
    sort(it.begin(),it.end(),[](const Item& a,const Item& b){
        return a.ratio > b.ratio;
    });
    double tp=0.0,rem = W;
    for(const auto& i:it){
        if(r<=0) break;
        if(it.w<=rem){
            tp += it.p;
            rem -= it.w;
            //Taken 100%
        }else{
            double f= rem/it.w;
            double g = it.p/it.w;
            tp += g;
            //Taken fractional
            rem = 0 ; 
        }
    }
 }

 //DP
 void mtx_mult(){
    void printoptimal(const vector<vector<int>>& s,int i,int j){
        if(i==j){
            cout << "A" << i ; 
            return ;
        }
        cout << "(" ;
        printoptimal(s,i,s[i][j]);
        printoptimal(s,s[i][j]+1,j);
        cout << ")" ; 
    }

    //Mtx A[i] = p[i-1] * p[i]
    vector<vector<long>> m(n+1,vector<long> (n+1,0));
    vector<vector<int>> s(n+1,vector<int>(n+1,0));

    for(int l=2;l<=n;l++){
        for(int i=1;i<=n-l+1;i++{
            int j=i+l-1;
            m[i][j] = LLONG_MAX;
            for(int k=i;k<j;k++{
                long c = m[i][k] + m[k+1][j]+ (long)p[i-1]*p[j]*p[k];
                if(c<m[i][j]){
                    m[i][j] = c ;
                    s[i][j] = k ; 
                }
            }
        }
    }
    cout << m[1][n] ; 
    printoptimal(s,1,n);
 }

 void knap_dp(){
    vector<int> we(n+1),p(n+1);
    //INPUT
    int W;
    vector<vector<int>> dp(n+1,vector<int>(W+1,0));
    for(int i=1;i<=n;i++){
        for(int w=0;w<=W;w++){
            if(we[i]<=w) 
                dp[i][w]=max(dp[i-1][w],p[i]+dp[i-1][w-we[i]]);
            else dp[i][w] = dp[i-1][w];
        }
    }
    //OP
    vector<int> selected ;
    int b = W;
    for(int i=n;i>=1;i--){
        if(dp[i][b]!=dp[i-1][b]){
            selected.push_back(i);
            w-=we[i];
        }
    }
    reverse(selected.begin(),selected.end());
    for(int i:selected)cout << idx << " ";
 }