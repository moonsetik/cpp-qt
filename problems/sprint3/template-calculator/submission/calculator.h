#pragma once

#include <string>
#include <optional>
#include <cmath>
#include <sstream>
#include "rational.h"
#include "pow.h"

using Error = std::string;

template<class Number>
class Calculator {
public:
    void Set(Number n) {
        result_ = n;
    }

    Number GetNumber() const {
        return result_;
    }

    std::optional<Error> Add(Number n) {
        result_ += n;
        return std::nullopt;
    }

    std::optional<Error> Sub(Number n) {
        result_ -= n;
        return std::nullopt;
    }

    std::optional<Error> Mul(Number n) {
        result_ *= n;
        return std::nullopt;
    }

    std::optional<Error> Div(Number n) {
        if constexpr (std::is_integral_v<Number> || std::is_same_v<Number, Rational>) {
            if (n == Number{0}) {
                return "Division by zero";
            }
        }
        result_ /= n;
        return std::nullopt;
    }

    std::optional<Error> Pow(Number n) {
        if constexpr (std::is_integral_v<Number>) {
            if (result_ == Number{0} && n == Number{0}) {
                return "Zero power to zero";
            }
            if (n < Number{0}) {
                return "Integer negative power";
            }
            result_ = IntegerPow(result_, n);
        } else if constexpr (std::is_same_v<Number, Rational>) {
            if (result_ == Number{0} && n == Number{0}) {
                return "Zero power to zero";
            }
            if (n.GetDenominator() != 1) {
                return "Fractional power is not supported";
            }
            result_ = ::Pow(result_, n);
        } else {
            result_ = std::pow(result_, n);
        }
        return std::nullopt;
    }

    void Save() {
        memory_ = result_;
    }

    void Load() {
        if (memory_.has_value()) {
            result_ = memory_.value();
        }
    }

    bool GetHasMem() const {
        return memory_.has_value();
    }

    void Negative() {
        result_ = -result_;
    }

    std::string GetNumberRepr() const {
        if constexpr (std::is_same_v<Number, Rational>) {
            std::ostringstream oss;
            oss << result_;
            return oss.str();
        } else {
            return std::to_string(result_);
        }
    }

private:
    Number result_{};
    std::optional<Number> memory_;
};
