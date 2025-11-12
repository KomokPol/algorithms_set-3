#include <cmath>
#include <iostream>
#include <random>
#include <algorithm>
#include <fstream>

bool IsBelong(double x, double y, double xc, double yc, double r) {
  return (pow(x - xc, 2) + pow(y - yc, 2) <= pow(r, 2));
}
double* CalcRectangle(double (&nums)[9]) {
  static double res[4];
  res[0] = std::min({nums[0] - nums[2], nums[3] - nums[5], nums[6] - nums[8]});
  res[1] = std::max({nums[0] + nums[2], nums[3] + nums[5], nums[6] + nums[8]});
  res[2] = std::min({nums[1] - nums[2], nums[4] - nums[5], nums[7] - nums[8]});
  res[3] = std::max({nums[1] + nums[2], nums[4] + nums[5], nums[7] + nums[8]});
  return res;
}
double MonteCarloArea(double* circles, double* rect, int n) {
  int m = 0;
    
  std::random_device rand_dev;
  std::mt19937 generator(rand_dev());
  std::uniform_real_distribution<double> distr1(rect[0], rect[1]);
  std::uniform_real_distribution<double> distr2(rect[2], rect[3]);
    
  for (int i = 0; i < n; ++i) {
    double x = distr1(generator);
    double y = distr2(generator);
    if (IsBelong(x, y, circles[0], circles[1], circles[2]) &&
        IsBelong(x, y, circles[3], circles[4], circles[5]) &&
        IsBelong(x, y, circles[6], circles[7], circles[8])) {
      ++m;
    }
  }
  double s_rect = (rect[1] - rect[0]) * (rect[3] - rect[2]);
  return (static_cast<double>(m) / n) * s_rect;
}

int main() {
  double nums[9] = {
    1.0, 1.0, 1.0,
    1.5, 2.0, sqrt(5.0)/2.0,
    2.0, 1.5, sqrt(5.0)/2.0
  };

  double s_exact = 0.25 * M_PI + 1.25 * asin(0.8) - 1.0;

  double* wide_rect = CalcRectangle(nums);
  double narrow_rect[4] = {2.0 - sqrt(5.0)/2.0, 2.0, 2.0 - sqrt(5.0)/2.0, 2.0};

  std::ofstream wide_file("wide_results.csv");
  std::ofstream narrow_file("narrow_results.csv");

  wide_file << "N,S_approx,relative_error\n";
  narrow_file << "N,S_approx,relative_error\n";

  for (int n = 100; n <= 100000; n += 500) {
    double s_wide = MonteCarloArea(nums, wide_rect, n);
    double error_wide = fabs(s_wide - s_exact) / s_exact;
    wide_file << n << "," << s_wide << "," << error_wide << "\n";
        
    double s_narrow = MonteCarloArea(nums, narrow_rect, n);
    double error_narrow = fabs(s_narrow - s_exact) / s_exact;
    narrow_file << n << "," << s_narrow << "," << error_narrow << "\n";
  }
    
  wide_file.close();
  narrow_file.close();
}