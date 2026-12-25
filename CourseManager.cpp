#include "CourseManager.hpp"

#include <algorithm>
#include <iterator>
#include <stdexcept>

namespace registration {

namespace {
constexpr double minimumGrade = 0.0;
constexpr double maximumGrade = 100.0;
}

std::set<int>& CourseManager::getCourse(const std::string& courseName) {
    auto course = courses_.find(courseName);
    if (course == courses_.end()) {
        throw std::invalid_argument("Course does not exist");
    }
    return course->second;
}

const std::set<int>& CourseManager::getCourse(const std::string& courseName) const {
    const auto course = courses_.find(courseName);
    if (course == courses_.end()) {
        throw std::invalid_argument("Course does not exist");
    }
    return course->second;
}

void CourseManager::addStudent(const StudentRecord& record) {
    const int studentId = getId(record);
    // Validate also when the caller constructs a tuple directly.
    const auto validRecord = createRecord(getName(record), studentId, getGrade(record));
    if (!students_.emplace(studentId, validRecord).second) {
        throw std::invalid_argument("Student ID already exists");
    }
}

StudentRecord CourseManager::getStudent(int studentId) const {
    const auto student = students_.find(studentId);
    if (student == students_.end()) {
        throw std::invalid_argument("Student does not exist");
    }
    return student->second;
}

void CourseManager::createCourse(const std::string& courseName) {
    if (!courses_.try_emplace(courseName).second) {
        throw std::invalid_argument("Course already exists");
    }
}

void CourseManager::enrollStudent(int studentId, const std::string& courseName) {
    if (!students_.contains(studentId)) {
        throw std::invalid_argument("Student does not exist");
    }
    auto& enrolled = getCourse(courseName);
    if (!enrolled.insert(studentId).second) {
        throw std::invalid_argument("Student is already enrolled");
    }
}

void CourseManager::removeStudent(int studentId, const std::string& courseName) {
    auto& enrolled = getCourse(courseName);
    if (enrolled.erase(studentId) == 0) {
        throw std::invalid_argument("Student is not enrolled");
    }
    // Removing an enrollment also removes its course-specific grade.
    auto courseGrades = grades_.find(courseName);
    if (courseGrades != grades_.end()) {
        courseGrades->second.erase(studentId);
    }
}

bool CourseManager::isEnrolled(int studentId, const std::string& courseName) const {
    const auto course = courses_.find(courseName);
    return course != courses_.end() && course->second.contains(studentId);
}

int CourseManager::getEnrollmentCount(const std::string& courseName) const {
    return static_cast<int>(getCourse(courseName).size());
}

std::vector<int> CourseManager::getEnrolledStudents(const std::string& courseName) const {
    const auto& enrolled = getCourse(courseName);
    return std::vector<int>(enrolled.begin(), enrolled.end());
}

std::vector<std::string> CourseManager::getStudentCourses(int studentId) const {
    std::vector<std::string> result;
    for (const auto& [courseName, enrolled] : courses_) {
        if (enrolled.contains(studentId)) {
            result.push_back(courseName);
        }
    }
    return result;
}

std::vector<int> CourseManager::studentsInBothCourses(
    const std::string& firstCourse, const std::string& secondCourse) const {
    const auto& first = getCourse(firstCourse);
    const auto& second = getCourse(secondCourse);
    std::vector<int> result;
    std::set_intersection(first.begin(), first.end(), second.begin(), second.end(),
                          std::back_inserter(result));
    return result;
}

std::vector<int> CourseManager::studentsInEitherCourse(
    const std::string& firstCourse, const std::string& secondCourse) const {
    const auto& first = getCourse(firstCourse);
    const auto& second = getCourse(secondCourse);
    std::vector<int> result;
    std::set_union(first.begin(), first.end(), second.begin(), second.end(),
                   std::back_inserter(result));
    return result;
}

void CourseManager::assignGrade(int studentId, const std::string& courseName, double grade) {
    if (!isEnrolled(studentId, courseName)) {
        throw std::invalid_argument("Student is not enrolled");
    }
    // A positive range check also rejects NaN and infinities.
    const bool validGrade = grade >= minimumGrade && grade <= maximumGrade;
    if (!validGrade) {
        throw std::invalid_argument("Grade must be between 0 and 100");
    }
    grades_[courseName][studentId] = grade;
}

double CourseManager::getCourseAverage(const std::string& courseName) const {
    if (!courses_.contains(courseName)) {
        throw std::invalid_argument("Course does not exist");
    }
    const auto courseGrades = grades_.find(courseName);
    if (courseGrades == grades_.end() || courseGrades->second.empty()) {
        throw std::invalid_argument("Course has no assigned grades");
    }
    double sum = 0.0;
    for (const auto& entry : courseGrades->second) {
        sum += entry.second;
    }
    return sum / static_cast<double>(courseGrades->second.size());
}

int CourseManager::getTotalStudents() const {
    return static_cast<int>(students_.size());
}

int CourseManager::getTotalCourses() const {
    return static_cast<int>(courses_.size());
}

std::vector<std::string> CourseManager::getAllCourses() const {
    std::vector<std::string> result;
    result.reserve(courses_.size());
    for (const auto& entry : courses_) {
        result.push_back(entry.first);
    }
    return result;
}

std::vector<int> CourseManager::getAllStudentIds() const {
    std::vector<int> result;
    result.reserve(students_.size());
    for (const auto& entry : students_) {
        result.push_back(entry.first);
    }
    return result;
}

} // namespace registration
