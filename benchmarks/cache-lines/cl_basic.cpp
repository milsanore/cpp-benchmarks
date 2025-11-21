#include <benchmark/benchmark.h>

#include <atomic>
#include <vector>

#include "../utils/env.h"

//////////////////////////////////////////////////////////////////////////////
/// Measure the performance impact of false sharing in multithreaded code.
//////////////////////////////////////////////////////////////////////////////

constexpr int64_t ITERS = 1'000'000;

struct Unpadded {
  std::atomic<uint64_t> x;
  std::atomic<double> y;
};

struct alignas(utils::Env::CACHE_LINE_SIZE) Padded {
  std::atomic<uint64_t> x;
  std::atomic<double> y;
};

/// @brief Unpadded benchmark (false sharing).
/// Creates a vector of the respective struct type, one per thread.
/// Each thread repeatedly increments its own atomic counter 1,000,000 times.
/// The benchmark is run with 1, 2, 4, and 8 threads to compare scalability.
static void BM_FalseSharing_Unpadded(benchmark::State& state) {
  const int threads = state.threads();
  std::vector<Unpadded> data(threads);

  const int idx = state.thread_index();
  for (auto _ : state) {
    for (int i = 0; i < 1'000'000; i++) {
      data[idx].x.fetch_add(1, std::memory_order_relaxed);
    }
  }

  // Add benchmark counters
  state.counters["OpsPerSecond"] = benchmark::Counter(ITERS, benchmark::Counter::kIsRate);

  // Optional throughput metric
  state.SetItemsProcessed(state.iterations() * ITERS);
}

/// @brief Padded benchmark (no false sharing)
/// Creates a vector of the respective struct type, one per thread.
/// Each thread repeatedly increments its own atomic counter 1,000,000 times.
/// The benchmark is run with 1, 2, 4, and 8 threads to compare scalability.
static void BM_FalseSharing_Padded(benchmark::State& state) {
  const int threads = state.threads();
  std::vector<Padded> data(threads);

  const int idx = state.thread_index();
  for (auto _ : state) {
    for (int i = 0; i < 1'000'000; i++) {
      data[idx].x.fetch_add(1, std::memory_order_relaxed);
    }
  }

  // Add benchmark counters
  state.counters["OpsPerSecond"] = benchmark::Counter(ITERS, benchmark::Counter::kIsRate);

  // Optional throughput metric
  state.SetItemsProcessed(state.iterations() * ITERS);
}

BENCHMARK(BM_FalseSharing_Unpadded)->Threads(1)->Threads(2)->Threads(4)->Threads(8);
BENCHMARK(BM_FalseSharing_Padded)->Threads(1)->Threads(2)->Threads(4)->Threads(8);
