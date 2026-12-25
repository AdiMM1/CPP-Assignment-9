#pragma once

#include "StudentRecord.hpp"

#include <map>
#include <set>
#include <string>
#include <vector>

namespace registration {

class CourseManager {
private:
    std::map<int, StudentRecord> students_;
    std::map<std::string, std::set<int>> courses_;
    // Each course has an independent map from student ID to assigned grade.
    std::map<std::string, std::map<int, double>> grades_;

    std::set<int>& getCourse(const std::string& courseName);
    const std::set<int>& getCourse(const std::string& courseName) const;

public:
    void addStudent(const StudentRecord& record);
    StudentRecord getStudent(int studentId) const;
    void createCourse(const std::string& courseName);
    void enrollStudent(int studentId, const std::string& courseName);
    void removeStudent(int studentId, const std::string& courseName);
    bool isEnrolled(int studentId, const std::string& courseName) const;
    int getEnrollmentCount(const std::string& courseName) const;
    std::vector<int> getEnrolledStudents(const std::string& courseName) const;
    std::vector<std::string> getStudentCourses(int studentId) const;
    std::vector<int> studentsInBothCourses(const std::string& firstCourse,
                                          const std::string& secondCourse) const;
    std::vector<int> studentsInEitherCourse(const std::string& firstCourse,
                                            const std::string& secondCourse) const;
    void assignGrade(int studentId, const std::string& courseName, double grade);
    double getCourseAverage(const std::string& courseName) const;
    int getTotalStudents() const;
    int getTotalCourses() const;
    std::vector<std::string> getAllCourses() const;
    std::vector<int> getAllStudentIds() const;
};

} // namespace registration
