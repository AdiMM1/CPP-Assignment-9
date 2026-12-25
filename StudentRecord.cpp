#include "StudentRecord.hpp"

#include <algorithm>
#include <iomanip>
#include <sstream>
#include <stdexcept>

namespace registration {

namespace {
constexpr double minimumGrade = 0.0;
constexpr double maximumGrade = 100.0;
constexpr int gradePrecision = 1;
}

StudentRecord createRecord(const std::string& name, int studentId, double grade) {
    if (studentId <= 0) {
        throw std::invalid_argument("Student ID must be positive");
    }
    // A positive range check also rejects NaN and infinities.
    const bool validGrade = grade >= minimumGrade && grade <= maximumGrade;
    if (!validGrade) {
        throw std::invalid_argument("Grade must be between 0 and 100");
    }
    return std::make_tuple(name, studentId, grade);
}

std::string getName(const StudentRecord& record) {
    return std::get<0>(record);
}

int getId(const StudentRecord& record) {
    return std::get<1>(record);
}

double getGrade(const StudentRecord& record) {
    return std::get<2>(record);
}

void unpackRecord(const StudentRecord& record, std::string& name,
                  int& studentId, double& grade) {
    std::tie(name, studentId, grade) = record;
}

std::string formatRecord(const StudentRecord& record) {
    std::ostringstream output;
    output << getName(record) << " (ID: " << getId(record)
           << ", Grade: " << std::fixed << std::setprecision(gradePrecision)
           << getGrade(record) << ')';
    return output.str();
}

double averageGrade(const std::vector<StudentRecord>& records) {
    if (records.empty()) {
        throw std::invalid_argument("Cannot average an empty record list");
    }
    double sum = 0.0;
    for (const auto& record : records) {
        sum += getGrade(record);
    }
    return sum / static_cast<double>(records.size());
}

StudentRecord bestStudent(const std::vector<StudentRecord>& records) {
    if (records.empty()) {
        throw std::invalid_argument("Cannot find the best student in an empty list");
    }
    const auto best = std::max_element(
        records.begin(), records.end(),
        [](const StudentRecord& left, const StudentRecord& right) {
            return getGrade(left) < getGrade(right);
        });
    return *best;
}

std::vector<StudentRecord> sortByGrade(const std::vector<StudentRecord>& records) {
    auto sorted = records;
    std::stable_sort(sorted.begin(), sorted.end(),
                     [](const StudentRecord& left, const StudentRecord& right) {
                         return getGrade(left) > getGrade(right);
                     });
    return sorted;
}

std::vector<StudentRecord> sortByName(const std::vector<StudentRecord>& records) {
    auto sorted = records;
    std::stable_sort(sorted.begin(), sorted.end(),
                     [](const StudentRecord& left, const StudentRecord& right) {
                         return std::get<0>(left) < std::get<0>(right);
                     });
    return sorted;
}

std::vector<StudentRecord> filterByGrade(const std::vector<StudentRecord>& records,
                                        double threshold) {
    std::vector<StudentRecord> filtered;
    for (const auto& record : records) {
        if (getGrade(record) > threshold) {
            filtered.push_back(record);
        }
    }
    return filtered;
}

} // namespace registration
