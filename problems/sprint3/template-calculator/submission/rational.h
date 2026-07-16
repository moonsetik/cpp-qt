#pragma once

#include <numeric>
#include <iostream>
#include <compare>
#include <cstdlib>

class Rational {
public:
    Rational() : numerator_(0), denominator_(1) {}
    Rational(int numerator) : numerator_(numerator), denominator_(1) {}
    Rational(int numerator, int denominator) : numerator_(numerator), denominator_(denominator) {
        if (denominator_ == 0) {
            std::abort();
        }
        Reduction();
    }
    Rational(const Rational&) = default;
    Rational& operator=(const Rational&) = default;

    Rational operator+(const Rational& other) const {
        int new_numerator = numerator_ * other.denominator_ + other.numerator_ * denominator_;
        int new_denominator = denominator_ * other.denominator_;
        return Rational(new_numerator, new_denominator);
    }

    Rational operator-(const Rational& other) const {
        int new_numerator = numerator_ * other.denominator_ - other.numerator_ * denominator_;
        int new_denominator = denominator_ * other.denominator_;
        return Rational(new_numerator, new_denominator);
    }

    Rational operator*(const Rational& other) const {
        int new_numerator = numerator_ * other.numerator_;
        int new_denominator = denominator_ * other.denominator_;
        return Rational(new_numerator, new_denominator);
    }

    Rational operator/(const Rational& other) const {
        int new_numerator = numerator_ * other.denominator_;
        int new_denominator = denominator_ * other.numerator_;
        return Rational(new_numerator, new_denominator);
    }

    Rational& operator+=(const Rational& other) {
        numerator_ = numerator_ * other.denominator_ + other.numerator_ * denominator_;
        denominator_ = denominator_ * other.denominator_;
        Reduction();
        return *this;
    }

    Rational& operator-=(const Rational& other) {
        numerator_ = numerator_ * other.denominator_ - other.numerator_ * denominator_;
        denominator_ = denominator_ * other.denominator_;
        Reduction();
        return *this;
    }

    Rational& operator*=(const Rational& other) {
        numerator_ = numerator_ * other.numerator_;
        denominator_ = denominator_ * other.denominator_;
        Reduction();
        return *this;
    }

    Rational& operator/=(const Rational& other) {
        numerator_ = numerator_ * other.denominator_;
        denominator_ = denominator_ * other.numerator_;
        Reduction();
        return *this;
    }

    Rational operator+() const {
        return *this;
    }

    Rational operator-() const {
        return Rational(-numerator_, denominator_);
    }

    friend std::istream& operator>>(std::istream& is, Rational& rational) {
        int numerator = 0;
        int denominator = 1;
        char slash;

        if (!(is >> numerator)) {
            return is;
        }

        if (is >> std::ws && is.peek() == '/') {
            is >> slash;
            if (is >> denominator) {
                if (denominator == 0) {
                    is.setstate(std::ios::failbit);
                    return is;
                }
                rational.numerator_ = numerator;
                rational.denominator_ = denominator;
                rational.Reduction();
            }
            else {
                is.setstate(std::ios::failbit);
            }
        }
        else {
            rational.numerator_ = numerator;
            rational.denominator_ = 1;
        }

        return is;
    }

    friend std::ostream& operator<<(std::ostream& os, const Rational& rational) {
        if (rational.denominator_ == 1) {
            os << rational.numerator_;
        }
        else {
            os << rational.numerator_ << " / " << rational.denominator_;
        }
        return os;
    }

    std::strong_ordering operator<=>(const Rational& other) const {
        int64_t left = static_cast<int64_t>(numerator_) * other.denominator_;
        int64_t right = static_cast<int64_t>(other.numerator_) * denominator_;
        return left <=> right;
    }

    bool operator==(const Rational& other) const {
        int64_t left = static_cast<int64_t>(numerator_) * other.denominator_;
        int64_t right = static_cast<int64_t>(other.numerator_) * denominator_;
        return left == right;
    }

    Rational Inv() const {
        return Rational(denominator_, numerator_);
    }

    int GetNumerator() const {
        return numerator_;
    }

    int GetDenominator() const {
        return denominator_;
    }

private:
    void Reduction() {
        if (denominator_ < 0) {
            numerator_ = -numerator_;
            denominator_ = -denominator_;
        }
        const int divisor = std::gcd(numerator_, denominator_);
        numerator_ /= divisor;
        denominator_ /= divisor;
    }

private:
    int numerator_;
    int denominator_;
};
