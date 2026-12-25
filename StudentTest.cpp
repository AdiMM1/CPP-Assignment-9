#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "StudentRecord.hpp"
#include "CourseManager.hpp"
#include "StringUtils.hpp"
#include "TypeTraitsUtils.hpp"

#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

using namespace registration;

TEST_CASE("Record accepts both grade boundaries") {
    CHECK(getGrade(createRecord("Low", 1, 0.0)) == 0.0);
    CHECK(getGrade(createRecord("High", 2, 100.0)) == 100.0);
}

TEST_CASE("Record retains a name containing spaces") {
    const auto record = createRecord("Anna Smith", 12, 76.5);
    CHECK(getName(record) == "Anna Smith");
    CHECK(getId(record) == 12);
    CHECK(getGrade(record) == doctest::Approx(76.5));
}

TEST_CASE("Record rejects nonfinite grades") {
    CHECK_THROWS_AS(createRecord("A", 1, std::numeric_limits<double>::quiet_NaN()),
                    std::invalid_argument);
    CHECK_THROWS_AS(createRecord("A", 1, std::numeric_limits<double>::infinity()),
                    std::invalid_argument);
}

TEST_CASE("Whole number grade is formatted with one decimal digit") {
    CHECK(formatRecord(createRecord("Dana", 42, 90.0)) == "Dana (ID: 42, Grade: 90.0)");
}

TEST_CASE("Average and best for one student") {
    const std::vector<StudentRecord> records = {createRecord("One", 1, 67.5)};
    CHECK(averageGrade(records) == doctest::Approx(67.5));
    CHECK(bestStudent(records) == records.front());
}

TEST_CASE("Best student keeps the first record in a tie") {
    const std::vector<StudentRecord> records = {
        createRecord("First", 1, 88.0), createRecord("Second", 2, 88.0)};
    CHECK(getId(bestStudent(records)) == 1);
}

TEST_CASE("Sorting leaves original records unchanged") {
    const std::vector<StudentRecord> records = {
        createRecord("Z", 1, 10.0), createRecord("A", 2, 90.0)};
    const auto byName = sortByName(records);
    const auto byGrade = sortByGrade(records);
    CHECK(getId(byName.front()) == 2);
    CHECK(getId(byGrade.front()) == 2);
    CHECK(getId(records.front()) == 1);
}

TEST_CASE("Sorting empty vectors returns empty vectors") {
    const std::vector<StudentRecord> empty;
    CHECK(sortByGrade(empty).empty());
    CHECK(sortByName(empty).empty());
}

TEST_CASE("Filtering excludes the exact grade threshold") {
    const std::vector<StudentRecord> records = {
        createRecord("A", 1, 70.0), createRecord("B", 2, 70.1)};
    const auto filtered = filterByGrade(records, 70.0);
    REQUIRE(filtered.size() == 1);
    CHECK(getId(filtered.front()) == 2);
}


TEST_CASE("Student belongs to two independent courses") {
    CourseManager manager;
    manager.addStudent(createRecord("A", 1, 80.0));
    manager.createCourse("Z");
    manager.createCourse("A");
    manager.enrollStudent(1, "Z");
    manager.enrollStudent(1, "A");
    CHECK(manager.isEnrolled(1, "Z"));
    CHECK(manager.isEnrolled(1, "A"));
    const std::vector<std::string> expected = {"A", "Z"};
    CHECK(manager.getStudentCourses(1) == expected);
}

TEST_CASE("Removing and then reenrolling a student works") {
    CourseManager manager;
    manager.addStudent(createRecord("A", 1, 80.0));
    manager.createCourse("CPP");
    manager.enrollStudent(1, "CPP");
    manager.removeStudent(1, "CPP");
    CHECK_FALSE(manager.isEnrolled(1, "CPP"));
    manager.enrollStudent(1, "CPP");
    CHECK(manager.getEnrollmentCount("CPP") == 1);
    CHECK(manager.getTotalStudents() == 1);
}

TEST_CASE("Disjoint course intersection is empty") {
    CourseManager manager;
    manager.addStudent(createRecord("A", 1, 0.0));
    manager.addStudent(createRecord("B", 2, 0.0));
    manager.createCourse("CPP");
    manager.createCourse("Math");
    manager.enrollStudent(1, "CPP");
    manager.enrollStudent(2, "Math");
    CHECK(manager.studentsInBothCourses("CPP", "Math").empty());
    const std::vector<int> expected = {1, 2};
    CHECK(manager.studentsInEitherCourse("CPP", "Math") == expected);
}

TEST_CASE("Union with the same course has no duplicates") {
    CourseManager manager;
    manager.addStudent(createRecord("A", 4, 80.0));
    manager.addStudent(createRecord("B", 2, 80.0));
    manager.createCourse("CPP");
    manager.enrollStudent(4, "CPP");
    manager.enrollStudent(2, "CPP");
    const std::vector<int> expected = {2, 4};
    CHECK(manager.studentsInEitherCourse("CPP", "CPP") == expected);
    CHECK(manager.studentsInBothCourses("CPP", "CPP") == expected);
}

TEST_CASE("Different courses keep independent grades") {
    CourseManager manager;
    manager.addStudent(createRecord("A", 1, 60.0));
    manager.createCourse("CPP");
    manager.createCourse("Math");
    manager.enrollStudent(1, "CPP");
    manager.enrollStudent(1, "Math");
    manager.assignGrade(1, "CPP", 85.0);
    manager.assignGrade(1, "Math", 91.0);
    CHECK(manager.getCourseAverage("CPP") == doctest::Approx(85.0));
    CHECK(manager.getCourseAverage("Math") == doctest::Approx(91.0));
    CHECK(getGrade(manager.getStudent(1)) == doctest::Approx(60.0));
}

TEST_CASE("Reassigning a grade replaces its previous value") {
    CourseManager manager;
    manager.addStudent(createRecord("A", 1, 80.0));
    manager.createCourse("CPP");
    manager.enrollStudent(1, "CPP");
    manager.assignGrade(1, "CPP", 40.0);
    manager.assignGrade(1, "CPP", 90.0);
    CHECK(manager.getCourseAverage("CPP") == doctest::Approx(90.0));
}

TEST_CASE("Course rejects nonfinite grades without changing valid grade") {
    CourseManager manager;
    manager.addStudent(createRecord("A", 1, 80.0));
    manager.createCourse("CPP");
    manager.enrollStudent(1, "CPP");
    manager.assignGrade(1, "CPP", 80.0);
    CHECK_THROWS_AS(manager.assignGrade(1, "CPP", std::numeric_limits<double>::quiet_NaN()),
                    std::invalid_argument);
    CHECK_THROWS_AS(manager.assignGrade(1, "CPP", std::numeric_limits<double>::infinity()),
                    std::invalid_argument);
    CHECK_THROWS_AS(manager.assignGrade(1, "CPP", -std::numeric_limits<double>::infinity()),
                    std::invalid_argument);
    CHECK(manager.getCourseAverage("CPP") == doctest::Approx(80.0));
}

TEST_CASE("Course average includes only assigned grades") {
    CourseManager manager;
    manager.addStudent(createRecord("A", 1, 50.0));
    manager.addStudent(createRecord("B", 2, 50.0));
    manager.createCourse("CPP");
    manager.enrollStudent(1, "CPP");
    manager.enrollStudent(2, "CPP");
    manager.assignGrade(1, "CPP", 80.0);
    CHECK(manager.getCourseAverage("CPP") == doctest::Approx(80.0));
    manager.assignGrade(2, "CPP", 0.0);
    CHECK(manager.getCourseAverage("CPP") == doctest::Approx(40.0));
}

TEST_CASE("Removed student's grade no longer affects average") {
    CourseManager manager;
    manager.addStudent(createRecord("A", 1, 50.0));
    manager.addStudent(createRecord("B", 2, 50.0));
    manager.createCourse("CPP");
    manager.enrollStudent(1, "CPP");
    manager.enrollStudent(2, "CPP");
    manager.assignGrade(1, "CPP", 30.0);
    manager.assignGrade(2, "CPP", 90.0);
    manager.removeStudent(1, "CPP");
    CHECK(manager.getCourseAverage("CPP") == doctest::Approx(90.0));
    manager.enrollStudent(1, "CPP");
    CHECK(manager.getCourseAverage("CPP") == doctest::Approx(90.0));
}

TEST_CASE("Empty manager starts with empty collections") {
    const CourseManager manager;
    CHECK(manager.getTotalStudents() == 0);
    CHECK(manager.getTotalCourses() == 0);
    CHECK(manager.getAllCourses().empty());
    CHECK(manager.getAllStudentIds().empty());
    CHECK_FALSE(manager.isEnrolled(1, "Missing"));
    CHECK_THROWS_AS(manager.getStudent(1), std::invalid_argument);
}

TEST_CASE("An existing course without grades has no average") {
    CourseManager manager;
    manager.createCourse("CPP");
    CHECK(manager.getEnrollmentCount("CPP") == 0);
    CHECK(manager.getEnrolledStudents("CPP").empty());
    CHECK_THROWS_AS(manager.getCourseAverage("CPP"), std::invalid_argument);
}

TEST_CASE("Split preserves leading and adjacent delimiters") {
    const std::vector<std::string> expected = {"", "a", "", "b", ""};
    CHECK(split(",a,,b,", ',') == expected);
}

TEST_CASE("Join preserves empty elements") {
    CHECK(join({"", "a", ""}, "/") == "/a/");
    CHECK(join({"a", "b"}, "") == "ab");
}

TEST_CASE("Trim preserves whitespace inside the string") {
    CHECK(trim("\r\t a  b \n") == "a  b");
    CHECK(trim("\f\v").empty());
}

TEST_CASE("Replacement shortens or deletes substrings") {
    CHECK(replaceAll("ababab", "ab", "x") == "xxx");
    CHECK(replaceAll("ababab", "ab", "").empty());
}

TEST_CASE("Replacement skips newly inserted matches") {
    CHECK(replaceAll("a", "a", "aa") == "aa");
    CHECK(replaceAll("aaaa", "aa", "a") == "aa");
}

TEST_CASE("Split and join reconstruct the original string") {
    const std::string input = ",alpha,,beta,";
    CHECK(join(split(input, ','), ",") == input);
}

TEST_CASE("Case conversion preserves digits and symbols") {
    CHECK(toUpper("a1-b?") == "A1-B?");
    CHECK(toLower("A1-B?") == "a1-b?");
}

TEST_CASE("Palindrome tolerates case and whitespace") {
    CHECK(isPalindrome("Never odd or even"));
    CHECK(isPalindrome("\t \n"));
    CHECK_FALSE(isPalindrome("abc def"));
}

TEST_CASE("Double reversal restores input") {
    const std::string input = "C++ Exercise 9!";
    CHECK(reverseString(reverseString(input)) == input);
}

TEST_CASE("Type traits support compile-time checks") {
    static_assert(isNumeric<unsigned int>());
    static_assert(isNumeric<long double>());
    static_assert(!isNumeric<std::vector<int>>());
    static_assert(areSameType<int, int>());
    static_assert(!areSameType<int, long>());
    CHECK(describeType<std::vector<int>>() == "other");
}

TEST_CASE("Floating conversion includes trailing zero and rounds") {
    CHECK(numericToString(2.5) == "2.50");
    CHECK(numericToString(4.567) == "4.57");
    CHECK(numericToString(-12) == "-12");
}

TEST_CASE("Integral addition widens before adding") {
    const int limit = std::numeric_limits<int>::max();
    const auto sum = safeAdd(limit, 1);
    CHECK(sum == static_cast<long long>(limit) + 1);
    static_assert(std::is_same_v<std::remove_cv_t<decltype(sum)>, long long>);
}

TEST_CASE("Integral addition detects overflow and underflow") {
    CHECK_THROWS_AS(safeAdd(std::numeric_limits<long long>::max(), 1),
                    std::overflow_error);
    CHECK_THROWS_AS(safeAdd(std::numeric_limits<long long>::min(), -1),
                    std::overflow_error);
}

TEST_CASE("Mixed floating and integral operands yield double") {
    const auto sum = safeAdd(-2.5F, 4);
    CHECK(sum == doctest::Approx(1.5));
    static_assert(std::is_same_v<std::remove_cv_t<decltype(sum)>, double>);
}

TEST_CASE("Value initialization of strings and vectors") {
    CHECK(getZero<std::string>().empty());
    CHECK(getZero<std::vector<int>>().empty());
    CHECK(getZero<int>() == 0);
}
