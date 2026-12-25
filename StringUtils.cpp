#include "StringUtils.hpp"

#include <algorithm>
#include <cctype>
#include <string>

namespace registration {

std::string toUpper(const std::string& input) {
    auto result = input;

    for (char& character : result) {
        character = static_cast<char>(
            std::toupper(static_cast<unsigned char>(character))
        );
    }

    return result;
}

std::string toLower(const std::string& input) {
    auto result = input;

    for (char& character : result) {
        character = static_cast<char>(
            std::tolower(static_cast<unsigned char>(character))
        );
    }

    return result;
}

std::string trim(const std::string& input) {
    const std::string whitespace = " \t\n\r\f\v";

    const auto first = input.find_first_not_of(whitespace);

    if (first == std::string::npos) {
        return {};
    }

    const auto last = input.find_last_not_of(whitespace);

    return input.substr(first, last - first + 1);
}

std::vector<std::string> split(const std::string& input,
                               char delimiter) {
    std::vector<std::string> parts;
    std::string part;

    for (const char character : input) {
        if (character == delimiter) {
            parts.push_back(part);
            part.clear();
        } else {
            part += character;
        }
    }

    parts.push_back(part);

    return parts;
}

std::string join(const std::vector<std::string>& parts,
                 const std::string& separator) {
    std::string result;
    bool first = true;

    for (const auto& part : parts) {
        if (!first) {
            result += separator;
        }

        result += part;
        first = false;
    }

    return result;
}

bool startsWith(const std::string& input,
                const std::string& prefix) {
    if (prefix.size() > input.size()) {
        return false;
    }

    return input.substr(0, prefix.size()) == prefix;
}

bool endsWith(const std::string& input,
              const std::string& suffix) {
    if (suffix.size() > input.size()) {
        return false;
    }

    return input.substr(input.size() - suffix.size()) == suffix;
}

std::string replaceAll(const std::string& input,
                       const std::string& from,
                       const std::string& replacement) {
    if (from.empty()) {
        return input;
    }

    auto result = input;
    auto position = result.find(from);

    while (position != std::string::npos) {
        result.replace(position, from.size(), replacement);

        position = result.find(
            from, position + replacement.size()
        );
    }

    return result;
}

int countChar(const std::string& input, char character) {
    return static_cast<int>(
        std::count(input.begin(), input.end(), character)
    );
}

bool isPalindrome(const std::string& input) {
    std::string normalized;

    for (const char character : toLower(input)) {
        if (std::isspace(
                static_cast<unsigned char>(character)) == 0) {
            normalized += character;
        }
    }

    return normalized == reverseString(normalized);
}

std::string reverseString(const std::string& input) {
    return std::string(input.rbegin(), input.rend());
}

} // namespace registration