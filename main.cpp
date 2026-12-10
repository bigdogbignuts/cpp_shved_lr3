#include <iostream>
#include <string>
#include "sort.h"

int main(){
	int nums[] = {42, -5, 17, 0, 99, 17, 3, -100, 8, 25};
	int n = sizeof(nums) / sizeof(nums[0]);

	sort(nums, nums + n, [](int a, int b){ return a < b; });
	for (int i=0; i<n; ++i) std::cout << nums[i] << " ";
	std::cout << "\n";

	sort(nums, nums + n, [](int a, int b){ return a > b; });
	for (int i=0; i<n; ++i) std::cout << nums[i] << " ";
	std::cout << "\n";

	std::string w[] = {"alpha", "beta", "gamma", "delta"};
	int wn = sizeof(w) / sizeof(w[0]);

	sort(w, w+wn, [](const std::string& a, const std::string& b){ return a < b; });
	for (int i=0; i<wn; ++i) std::cout << w[i] << " ";
	std::cout << "\n";

	return 0;
}