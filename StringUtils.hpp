#pragma once

#include <string>
#include <vector>

namespace registration {

std::string toUpper(const std::string& input);
std::string toLower(const std::string& input);
std::string trim(const std::string& input);
std::vector<std::string> split(const std::string& input, char delimiter);
std::string join(const std::vector<std::string>& parts, const std::string& separator);
bool startsWith(const std::string& input, const std::string& prefix);
bool endsWith(const std::string& input, const std::string& suffix);
std::string replaceAll(const std::string& input, const std::string& from,
                       const std::string& replacement);
int countChar(const std::string& input, char character);
bool isPalindrome(const std::string& input);
std::string reverseString(const std::string& input);

} // namespace registration
