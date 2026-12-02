// Компиляция на Raspberry Pi 5:
// g++ -O3 -mcpu=cortex-a76 -o arm_pi5_demo arm_pi5_demo.cpp
// (флаг -mcpu=cortex-a76 включает NEON и DotProd для Cortex-A76)

#include <iostream>
#include <vector>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdlib>

#if defined(__ARM_NEON) || defined(__aarch64__)
#include <arm_neon.h>
#define HAS_NEON 1
#else
#define HAS_NEON 0
#endif

// ------------------------------------------------------------
// Скалярная реализация: Евклидово расстояние между векторами
// ------------------------------------------------------------
float euclidean_distance_scalar(const float* a, const float* b, std::size_t n) {
    float sum = 0.0f;
    for (std::size_t i = 0; i < n; ++i) {
        float diff = a[i] - b[i];
        sum += diff * diff;
    }
    return std::sqrt(sum);
}

// ------------------------------------------------------------
// NEON-реализация: обрабатываем по 4 float за итерацию
// (128-битный регистр NEON на Cortex-A76)
// ------------------------------------------------------------
#if HAS_NEON
float euclidean_distance_neon(const float* a, const float* b, std::size_t n) {
    float32x4_t sum_vec = vdupq_n_f32(0.0f);
    std::size_t i = 0;

    // Основной цикл: 4 элемента за шаг
    for (; i + 4 <= n; i += 4) {
        float32x4_t va = vld1q_f32(a + i);
        float32x4_t vb = vld1q_f32(b + i);
        float32x4_t diff = vsubq_f32(va, vb);
        sum_vec = vmlaq_f32(sum_vec, diff, diff); // sum += diff * diff
    }

    // Горизонтальное сложение 4-х лейнов
    float32x2_t low  = vget_low_f32(sum_vec);
    float32x2_t high = vget_high_f32(sum_vec);
    float32x2_t pair_sum = vadd_f32(low, high);
    float total = vget_lane_f32(pair_sum, 0) + vget_lane_f32(pair_sum, 1);

    // Хвост (если n не кратно 4)
    for (; i < n; ++i) {
        float diff = a[i] - b[i];
        total += diff * diff;
    }
    return std::sqrt(total);
}
#endif

// ------------------------------------------------------------
// Бенчмарк: замер среднего времени выполнения
// ------------------------------------------------------------
template <typename Func>
double benchmark(Func f, const float* a, const float* b, std::size_t n, int iterations) {
    // Прогрев
    volatile float warmup = f(a, b, n);
    (void)warmup;

    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < iterations; ++i) {
        volatile float r = f(a, b, n);
        (void)r;
    }
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> elapsed = end - start;
    return elapsed.count() / iterations;
}

int main() {
    std::cout << "=== Демонстрация преимуществ ARM Cortex-A76 (Raspberry Pi 5) ===\n\n";

    // 1. Проверка платформы
#if defined(__aarch64__)
    std::cout << "[Платформа] AArch64 (ARMv8+) подтверждён.\n";
#else
    std::cout << "[Платформа] Не AArch64. NEON-демонстрация может быть недоступна.\n";
#endif

#if HAS_NEON
    std::cout << "[SIMD] NEON доступен: да.\n";
#else
    std::cout << "[SIMD] NEON недоступен: программа покажет только скалярный вариант.\n";
#endif

#if defined(__ARM_FEATURE_DOTPROD)
    std::cout << "[ISA] DotProd (SDOT/UDOT): доступен (ускоряет целочисленные операции).\n";
#endif
    std::cout << "\n";

    // 2. Подготовка данных
    const std::size_t N = 100'000'000; // 1 млн float = 4 МБ на вектор
    const int ITERATIONS = 10000;

    std::vector<float> a(N), b(N);
    std::srand(42);
    for (std::size_t i = 0; i < N; ++i) {
        a[i] = static_cast<float>(std::rand()) / RAND_MAX;
        b[i] = static_cast<float>(std::rand()) / RAND_MAX;
    }

    std::cout << "Размер векторов: " << N << " элементов float\n";
    std::cout << "Итераций бенчмарка: " << ITERATIONS << "\n\n";

    // 3. Скалярный замер
    double t_scalar = benchmark(euclidean_distance_scalar, a.data(), b.data(), N, ITERATIONS);
    std::cout << "Скалярная реализация: " << t_scalar << " мс (в среднем)\n";

#if HAS_NEON
    // 4. NEON-замер
    double t_neon = benchmark(euclidean_distance_neon, a.data(), b.data(), N, ITERATIONS);
    std::cout << "NEON-реализация:     " << t_neon << " мс (в среднем)\n";

    // 5. Ускорение
    double speedup = t_scalar / t_neon;
    std::cout << "\n>>> Ускорение за счёт NEON: " << speedup << "x\n";
    std::cout << ">>> На Cortex-A76 это также означает меньшее энергопотребление\n";
    std::cout << "    на ту же задачу (быстрее завершили — раньше ушли в idle).\n";
#else
    std::cout << "\nNEON-часть пропущена (не ARM-платформа).\n";
#endif

    std::cout << "\nГотово.\n";
    return 0;
}
