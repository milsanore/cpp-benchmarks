#include <benchmark/benchmark.h>

class Fixture1 : public benchmark::Fixture {
 public:
  /// @brief deterministically build an initial, fully-populated, bid-side of the book
  void SetUp([[maybe_unused]] const benchmark::State& state) override {}

  void TearDown([[maybe_unused]] const benchmark::State& state) override {}
};

/// @brief deterministically populate the order book
BENCHMARK_DEFINE_F(Fixture1, BENCH_1)(benchmark::State& state) {
  [[maybe_unused]] int i = 0;
  for (auto _ : state) {
    i++;
  }

  state.counters["Updates/sec"] =
      benchmark::Counter(state.iterations(), benchmark::Counter::kIsRate);
}

BENCHMARK_REGISTER_F(Fixture1, BENCH_1);  //->Iterations(500'000);
