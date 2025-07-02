#ifndef METRICS_HPP
#define METRICS_HPP

#include <chrono>
#include <fstream>
#include <functional>
#include <iomanip>
#include <iostream>
#include <string>
#include <type_traits>

class Metrics {
public:
  // For functions that return a value
  template <typename Func, typename... Args>
  static auto measure(const std::string &description, Func &&function,
                      Args &&...args) ->
      typename std::enable_if<
          !std::is_void_v<std::invoke_result_t<Func, Args...>>,
          std::invoke_result_t<Func, Args...>>::type {
    printHeader(description);
    printMemoryUsage("Before");

    auto start = std::chrono::high_resolution_clock::now();
    auto result =
        std::invoke(std::forward<Func>(function), std::forward<Args>(args)...);
    auto end = std::chrono::high_resolution_clock::now();

    printMemoryUsage("After");
    printTime(start, end);
    printFooter();

    return result;
  }

  // For void-returning functions
  template <typename Func, typename... Args>
  static auto measure(const std::string &description, Func &&function,
                      Args &&...args) ->
      typename std::enable_if<
          std::is_void_v<std::invoke_result_t<Func, Args...>>, void>::type {
    printHeader(description);
    printMemoryUsage("Before");

    auto start = std::chrono::high_resolution_clock::now();
    std::invoke(std::forward<Func>(function), std::forward<Args>(args)...);
    auto end = std::chrono::high_resolution_clock::now();

    printMemoryUsage("After");
    printTime(start, end);
    printFooter();
  }

private:
  static void printHeader(const std::string &desc) {
    std::cout << "\n======= METRICS: " << desc << " =======\n";
  }

  static void printFooter() {
    std::cout << "========================================\n\n";
  }

  static void printMemoryUsage(const std::string &stage) {
    std::ifstream file("/proc/self/status");
    std::string line;
    long vmrss_kb = -1;
    long vmsize_kb = -1;

    while (std::getline(file, line)) {
      if (line.find("VmRSS:") == 0) {
        vmrss_kb = extractKB(line);
      } else if (line.find("VmSize:") == 0) {
        vmsize_kb = extractKB(line);
      }
    }

    std::cout << "[" << stage << " memory usage]\n";
    if (vmrss_kb != -1)
      std::cout << "  - Physical memory in use (VmRSS):  " << vmrss_kb
                << " kB (" << std::fixed << std::setprecision(2)
                << vmrss_kb / 1024.0 << " MB)\n";
    if (vmsize_kb != -1)
      std::cout << "  - Total virtual memory (VmSize):   " << vmsize_kb
                << " kB (" << std::fixed << std::setprecision(2)
                << vmsize_kb / 1024.0 << " MB)\n";
  }

  static long extractKB(const std::string &line) {
    std::size_t start = line.find_first_of("0123456789");
    if (start == std::string::npos)
      return -1;
    return std::stol(line.substr(start));
  }

  static void
  printTime(const std::chrono::high_resolution_clock::time_point &start,
            const std::chrono::high_resolution_clock::time_point &end) {
    auto duration_ms =
        std::chrono::duration_cast<std::chrono::milliseconds>(end - start)
            .count();
    double duration_s = duration_ms / 1000.0;

    std::cout << "[Execution time]\n";
    std::cout << "  - " << std::fixed << std::setprecision(3) << duration_s
              << " seconds\n";
  }
};

#endif // METRICS_HPP
