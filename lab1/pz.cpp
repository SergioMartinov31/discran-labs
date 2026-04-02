#include <iostream>
#include <vector>
#include <iostream>

using namespace std;

void merge(vector<int> &array,int l, int mid, int r){
    vector<int> s(r - l);
    int i = l, j = mid, key = 0;

    while (i < mid && j < r){
        if (array[i] <= array[j]){
            s[key] = array[i]; 
            i++;
        } else {
            s[key] = array[j];
            j++;
        }
        key++;
    }

    while (i < mid){
        s[key] = array[i];
        i++;
        key++;
    }

    while (j < r) {
        s[key] = array[j];
        j++;
        key++;
    }
    
    for (int k = 0; k < r - l; k++){
        array[l+k] = s[k];
    }
}




// [2, 4, 5, 7, 1, 3, 6, 8] -> [2, 4, 5, 7] [1, 3, 6, 8] -> [2, 4] [5, 7] [1, 3] [6, 8] -> [2] [4] [5] [7] [1] [3] [6] [8]
void mergeSortRecursively(vector<int> &array, int l, int r){
    if (r - l <= 1) return;
    int mid = l + (r - l) / 2; 
    mergeSortRecursively(array, l, mid);
    mergeSortRecursively(array, mid , r);
    merge(array, l, mid, r);
}



void bucketSort(vector<float> & nums){
    int n = nums.size();
    if (n == 0) return;
    vector<vector<float>> buckets(n);

    for (float num : nums){
        int bucketIndex = n * num; 

        buckets[bucketIndex].push_back(num);
    }

    for (int i = 0; i < n; i++){
        sort(buckets[i].begin(), buckets[i].end());
    }

    int index = 0;
    for (int i = 0; i < buckets.size(); i++){
        for (const auto &elem: buckets[i]){
            nums[index++] = elem;
        }
    }
}


int main() {
    vector<int> array = {2, 4, 5, 7, 1, 3, 6, 8};
    mergeSortRecursively(array, 0, array.size());

    for (int x : array) {
    cout << x << ' ';
    }
    cout << '\n';


    vector<float> nums = {0.42, 0.32, 0.23, 0.52, 0.25, 0.47, 0.51};
    bucketSort(nums);

    for (float x : nums) {
    cout << x << ' ';
    }
    cout << '\n';
    return 0;
}


