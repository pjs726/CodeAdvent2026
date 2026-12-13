#include <iostream>
#include <fstream>

#include <vector>
#include <unordered_map>
#include <queue>

// Get list of numbers from input text file
std::vector<int> getNumbers() {
    std::vector<int> numList;
    int num;

    std::ifstream file("input.txt");
    if (!file) {
        std::cerr << "Issue with reading input.\n" ;
    }

    while (file >> num) {
        numList.push_back(num);
    }

    return numList;
}

int main() {

    std::vector<int> numList;
    numList = getNumbers();

    // Find frequencies of all numbers in the input list
    std::unordered_map<int, int> numFreqMap;
    for (int num : numList) {
        if (numFreqMap.contains(num)) {
            numFreqMap[num] = numFreqMap[num] + 1;
        }
        else {
            numFreqMap[num] = 1;
        }
    }

    // Get three most frequent numbers
    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<std::pair<int, int>>> minHeap;

    // Iterate through the frequency hashmap and update the minHeap
    int count = 0;
    for (const auto& [num, frequency] : numFreqMap) {
        if (count < 3) {
            minHeap.push({frequency, num});
            count++;
        }
        else {
            if (frequency >= minHeap.top().first) {
                minHeap.pop();
                minHeap.push({frequency, num});
            }
        }
    }

    double output = 1;

    while (!minHeap.empty()) {
        output = output * minHeap.top().second;
        minHeap.pop();
    }

    std::cout << std::fixed << output;
 
    return 0;
}

