#pragma once
#include <cstdint>
#include <vector>
#include <numbers>
#include <cassert>
#include <algorithm>
#include <iterator>
enum class SignalType {
    kSin,
    kCos,
    kMeander
};

struct SignalData {
    SignalType signal_type; // Тип сигнала.
    int samples;            // Длина сигнала.
    int wave_length;        // Длина волны.
    int16_t amplitude;      // Максимальное значение.
    double cycle;           // Скважность меандра.
};

inline void ReplicateSignal(std::vector<int16_t>& signal, size_t desired_length) {
    if (signal.empty()) return;

    size_t current_size = signal.size();
    if (current_size >= desired_length) return;

    signal.reserve(desired_length);

    while (signal.size() < desired_length) {
        size_t remaining = desired_length - signal.size();
        size_t to_copy = std::min(current_size, remaining);
        std::copy_n(signal.begin(), to_copy, std::back_inserter(signal));
    }
}

inline std::vector<int16_t> GenerateSignal(SignalData data) {
    std::vector<int16_t> signal;

    switch(data.signal_type) {
    case SignalType::kSin: {
        signal.reserve(data.wave_length);
        auto generator = [=, i = 0]() mutable {
            return static_cast<int16_t>(data.amplitude * sin(i++ * 2 * std::numbers::pi / data.wave_length));
        };
        std::generate_n(std::back_inserter(signal), data.wave_length, generator);
        ReplicateSignal(signal, data.samples);
        break;
    }
    case SignalType::kCos: {
        signal.reserve(data.wave_length);
        auto generator = [=, i = 0]() mutable {
            return static_cast<int16_t>(data.amplitude * cos(i++ * 2 * std::numbers::pi / data.wave_length));
        };
        std::generate_n(std::back_inserter(signal), data.wave_length, generator);
        ReplicateSignal(signal, data.samples);
        break;
    }
    case SignalType::kMeander: {
        signal.reserve(data.samples);
        int positive_samples = static_cast<int>(data.cycle * data.wave_length);
        // Создаем одну волну напрямую в signal
        std::fill_n(std::back_inserter(signal), positive_samples, data.amplitude);
        std::fill_n(std::back_inserter(signal), data.wave_length - positive_samples, -data.amplitude);
        ReplicateSignal(signal, data.samples);
        break;
    }
    }
    return signal;
}

inline void ApplyDecayAndAttack(std::vector<int16_t>& signal, size_t max_length) {
    // Атака - к началу сигнала
    size_t attack_len = std::min(signal.size(), max_length);
    auto attack_trans = [=, i = 0](int16_t source) mutable {
        double factor = static_cast<double>(i++) / attack_len;
        return static_cast<int16_t>(source * factor);
    };
    std::transform(signal.begin(), signal.begin() + attack_len, signal.begin(), attack_trans);

    // Затухание - к концу сигнала (ИСПРАВЛЕНО)
    size_t decay_len = std::min(signal.size(), max_length);
    auto decay_trans = [=, i = decay_len](int16_t source) mutable {
        double factor = static_cast<double>(i) / decay_len;
        --i;
        return static_cast<int16_t>(source * factor);
    };
    auto start_pos = signal.end() - decay_len;
    std::transform(start_pos, signal.end(), start_pos, decay_trans);
}
