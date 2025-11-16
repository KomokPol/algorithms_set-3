#include <iostream>
#include <vector>
#include <random>
#include <numeric> 
#include <chrono>
#include <fstream>
#include <algorithm>

void InsertionSort(std::vector<int>& arr, int left, int right) {
  for (int i = left + 1; i < right + 1; ++i) {
    int key = arr[i];
    int j = i - 1;

    while (j >= left && arr[j] > key) {
      arr[j + 1] = arr[j];
      --j;
    }

    arr[j + 1] = key;
  }
}

void Merge(std::vector<int>& arr, int left, int mid, int right) {
  std::vector<int> temp_arr;
  temp_arr.reserve(right - left + 1);

  int i = left;
  int j = mid + 1;
  while (i <= mid && j <= right) {
    if (arr[i] <= arr[j]) {
      temp_arr.push_back(arr[i++]);
    } else {
      temp_arr.push_back(arr[j++]);
    }
  }
    
  while (i <= mid) {
    temp_arr.push_back(arr[i++]);
  }
  while (j <= right) {
    temp_arr.push_back(arr[j++]);
  }

  std::copy(temp_arr.begin(), temp_arr.end(), arr.begin() + left);
}

void MergeSort(std::vector<int>& arr, int left, int right) {
  if (left < right) {
    int mid = left + (right - left) / 2;
    MergeSort(arr, left, mid);
    MergeSort(arr, mid + 1, right);
    Merge(arr, left, mid, right);
  }
}

void MergeInsertionSort(std::vector<int>& arr, int left, int right, int threshold) {
  if (right - left + 1 <= threshold) {
    InsertionSort(arr, left, right);
  } else {
    int mid = left + (right - left) / 2;
    MergeInsertionSort(arr, left, mid, threshold);
    MergeInsertionSort(arr, mid + 1, right, threshold);
    Merge(arr, left, mid, right);
  }
}

class ArrayGenerator {
  public:
  static std::vector<int> GenerateRandom(int size) {
    std::vector<int> arr = {};
    std::random_device rand_dev;
    std::mt19937 generator(rand_dev());
    std::uniform_int_distribution<int> distr(0, 10000);
    
    for (int i = 0; i < size; ++i) {
      int num = distr(generator);
      arr.push_back(num);
    }
    return arr;
  }
  static std::vector<int> GenerationReverse(int size) {
    std::vector<int> arr = {};

    for (int i = size; i > 0; --i) {
      arr.push_back(i);
    }
    return arr;
  }
  static std::vector<int> GenerationNearlySorted(int size, int swap_count = 100) {
    std::vector<int> arr = {};

    for (int i = 0; i < size; ++i) {
      arr.push_back(i);
    }

    std::random_device rand_dev;
    std::mt19937 generator(rand_dev());
    std::uniform_int_distribution<int> distr(0, size - 1);
        
    for (int i = 0; i < swap_count; ++i) {
      int index1 = distr(generator);
      int index2 = distr(generator);
      std::swap(arr[index1], arr[index2]);
    }
    return arr;
  }
};

class SortTester {
  public:
  static int64_t TestMergeSort(std::vector<int> arr, int runs = 5) {
    std::vector<int64_t> times;

    for (int i = 0; i < runs; ++i) {
      std::vector<int> copy_arr = arr;
      auto start = std::chrono::high_resolution_clock::now();
      MergeSort(copy_arr, 0, static_cast<int>(copy_arr.size()) - 1);
      auto elapsed = std::chrono::high_resolution_clock::now() - start;
      int64_t microsec = std::chrono::duration_cast<std::chrono::microseconds>(elapsed).count();
      times.push_back(microsec);
    }

    std::sort(times.begin(), times.end());
    return times[times.size() / 2];
  }
  static int64_t TestMergeInsertionSort(std::vector<int> arr, int threshold, int runs = 5) {
    std::vector<int64_t> times;

    for (int i = 0; i < runs; ++i) {
      std::vector<int> copy_arr = arr;
      auto start = std::chrono::high_resolution_clock::now();
      MergeInsertionSort(copy_arr, 0,  static_cast<int>(copy_arr.size()) - 1, threshold);
      auto elapsed = std::chrono::high_resolution_clock::now() - start;
      int64_t microsec = std::chrono::duration_cast<std::chrono::microseconds>(elapsed).count();
      times.push_back(microsec);
    }

    std::sort(times.begin(), times.end());
    return times[times.size() / 2];
  }
};

int main() {
  std::vector<int> thresholds = {100, 200, 300, 400};

  std::cout << "Генерация массивов...\n";
  std::vector<int> random_arr = ArrayGenerator::GenerateRandom(100000);
  std::vector<int> reverse_arr = ArrayGenerator::GenerationReverse(100000);
  std::vector<int> nearly_arr = ArrayGenerator::GenerationNearlySorted(100000);

  std::vector<std::pair<std::vector<int>, std::string>> test_cases = {
    {random_arr, "random"},
    {reverse_arr, "reversed"},
    {nearly_arr, "nearly_sorted"}
  };

  std::random_device rd;
  std::mt19937 gen(rd());

  for (const auto& [arr, arr_type] : test_cases) {
    std::cout << "\nТестирование на массиве типа: " << arr_type << '\n';
    std::ofstream file(arr_type + "_results.csv");

    file << "N,merge_sort";
    for (int threshold : thresholds) {
      file << ",merge_inrestion_sort_threshold_" << threshold;
    }
    file << "\n";

    for (int size = 500; size <= 100000; size += 100) {
      if (size % 10000 == 0) {
        std::cout << "Обработано: " << size << "/100000\n";
      }

      std::uniform_int_distribution<int> dist(0, 100000 - size);
      int start_index = dist(gen);
      std::vector<int> subarr(arr.begin() + start_index, arr.begin() + start_index + size);
      
      int64_t merge_time = SortTester::TestMergeSort(subarr);
      file << size << "," << merge_time;

      for (int threshold : thresholds) {
        int64_t merge_insertion_time = SortTester::TestMergeInsertionSort(subarr, threshold);
        file << "," << merge_insertion_time;
      }
      file << "\n";
    }
    file.close();
    std::cout << "\nРезультаты для " << arr_type << " сохранены в файл\n";
  }
}