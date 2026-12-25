#pragma once

#include <iomanip>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>

namespace registration {

template <typename T>
std::string describeType() {
    if constexpr (std::is_integral_v<T>) {
        return "integral";
    } else if constexpr (std::is_floating_point_v<T>) {
        return "floating-point";
    } else if constexpr (std::is_same_v<T, std::string>) {
        return "string";
    } else if constexpr (std::is_pointer_v<T>) {
        return "pointer";
    } else {
        return "other";
    }
}

template <typename T>
constexpr bool isNumeric() {
    return std::is_arithmetic_v<T>;
}

template <typename T, typename U>
constexpr bool areSameType() {
    return std::is_same_v<T, U>;
}

template <typename T>
std::string numericToString(T value) {
    static_assert(isNumeric<T>(), "numericToString requires a numeric type");
    if constexpr (std::is_integral_v<T>) {
        return std::to_string(value);
    } else {
        constexpr int decimalPlaces = 2;
        std::ostringstream output;
        output << std::fixed << std::setprecision(decimalPlaces) << value;
        return output.str();
    }
}

namespace detail {

template <typename T>
long long checkedIntegralConversion(T value) {
    if constexpr (std::numeric_limits<T>::digits >
                  std::numeric_limits<long long>::digits) {
        if (value > static_cast<T>(std::numeric_limits<long long>::max())) {
            throw std::overflow_error("Integral operand cannot fit in long long");
        }
        if constexpr (std::is_signed_v<T>) {
            if (value < static_cast<T>(std::numeric_limits<long long>::min())) {
                throw std::overflow_error("Integral operand cannot fit in long long");
            }
        }
    }
    return static_cast<long long>(value);
}

} // namespace detail

template <typename T, typename U>
auto safeAdd(T left, U right)
    -> std::conditional_t<std::is_integral_v<T> && std::is_integral_v<U>,
                          long long, double> {
    static_assert(isNumeric<T>() && isNumeric<U>(), "safeAdd requires numeric types");
    if constexpr (std::is_integral_v<T> && std::is_integral_v<U>) {
        const long long first = detail::checkedIntegralConversion(left);
        const long long second = detail::checkedIntegralConversion(right);
        // Check before addition to avoid signed integer overflow.
        if ((second > 0 && first > std::numeric_limits<long long>::max() - second) ||
            (second < 0 && first < std::numeric_limits<long long>::min() - second)) {
            throw std::overflow_error("Integral sum cannot fit in long long");
        }
        return first + second;
    } else {
        return static_cast<double>(left) + static_cast<double>(right);
    }
}

template <typename T>
T getZero() {
    return T{};
}

} // namespace registration
