#include <gtest/gtest.h>

#include <memory>
#include <stdexcept>

#include "lab06/criteria/average_grade_criterion.hpp"
#include "lab06/criteria/course_criterion.hpp"
#include "lab06/entities/budget_student.hpp"
#include "lab06/entities/contract_student.hpp"
#include "lab06/entities/course.hpp"
#include "lab06/entities/enrollment.hpp"
#include "lab06/repositories/university_repository.hpp"
#include "lab06/services/university_command_service.hpp"
#include "lab06/services/university_query_service.hpp"

// 1. Budget student

TEST(StudentTest, BudgetStudentCreation) {
    BudgetStudent student(1, "Ivan", "Ivanov", 2);

    EXPECT_EQ(student.id(), 1);
    EXPECT_EQ(student.name(), "Ivan");
    EXPECT_EQ(student.surname(), "Ivanov");
    EXPECT_EQ(student.year(), 2);

    const Student& base = student;

    EXPECT_EQ(base.tuition_fee(), 0);
    EXPECT_TRUE(base.is_eligible_for_scholarship(true));
    EXPECT_FALSE(base.is_eligible_for_scholarship(false));
}

// 2. Contract student

TEST(StudentTest, ContractStudentCreation) {
    ContractStudent student(1, "Ivan", "Ivanov", 2, 150000, 2029);

    EXPECT_EQ(student.contract_end_year(), 2029);

    const Student& base = student;

    EXPECT_EQ(base.tuition_fee(), 150000);
    EXPECT_FALSE(base.is_eligible_for_scholarship(true));
    EXPECT_FALSE(base.is_eligible_for_scholarship(false));
}

// 3. Invalid student data

TEST(StudentTest, InvalidStudentData) {
    EXPECT_THROW(BudgetStudent(0, "Ivan", "Ivanov", 2), std::invalid_argument);

    EXPECT_THROW(BudgetStudent(1, "", "Ivanov", 2), std::invalid_argument);

    EXPECT_THROW(BudgetStudent(1, "Ivan", "Ivanov", 7), std::invalid_argument);

    EXPECT_THROW(ContractStudent(1, "Ivan", "Ivanov", 2, -100, 2029), std::invalid_argument);
}

// 4. Invalid course data

TEST(CourseTest, InvalidCourseData) {
    EXPECT_THROW(Course(0, "Math", 72), std::invalid_argument);

    EXPECT_THROW(Course(1, "", 72), std::invalid_argument);

    EXPECT_THROW(Course(1, "Math", -10), std::invalid_argument);
}

// 5. Invalid grade

TEST(EnrollmentTest, InvalidGrade) {
    Enrollment enrollment(1, 10);

    EXPECT_EQ(enrollment.grade(), Grade::NotGraded);

    enrollment.set_grade(Grade::Excellent);

    EXPECT_EQ(enrollment.grade(), Grade::Excellent);

    EXPECT_THROW(enrollment.set_grade(static_cast<Grade>(10)), std::invalid_argument);

    EXPECT_EQ(enrollment.grade(), Grade::Excellent);
}

// 6. Add and find student

TEST(RepositoryTest, AddAndFindStudent) {
    UniversityRepository repository;

    ASSERT_TRUE(repository.add_student(std::make_unique<BudgetStudent>(1, "Ivan", "Ivanov", 2)));

    const Student* student = repository.find_student(1);

    ASSERT_NE(student, nullptr);

    EXPECT_EQ(student->name(), "Ivan");
    EXPECT_EQ(student->year(), 2);

    EXPECT_EQ(repository.students().size(), 1u);
    EXPECT_EQ(repository.find_student(999), nullptr);
}

// 7. Duplicate student ID

TEST(RepositoryTest, RejectDuplicateStudentId) {
    UniversityRepository repository;

    ASSERT_TRUE(repository.add_student(std::make_unique<BudgetStudent>(1, "Ivan", "Ivanov", 2)));

    EXPECT_FALSE(repository.add_student(
        std::make_unique<ContractStudent>(1, "Alex", "Petrov", 3, 150000, 2029)));

    EXPECT_EQ(repository.students().size(), 1u);

    const Student* student = repository.find_student(1);

    ASSERT_NE(student, nullptr);
    EXPECT_EQ(student->name(), "Ivan");
}

// 8. Update student

TEST(CommandServiceTest, UpdateStudent) {
    UniversityRepository repository;
    UniversityCommandService command(repository);

    ASSERT_TRUE(command.add_student(std::make_unique<BudgetStudent>(1, "Ivan", "Ivanov", 2)));

    ASSERT_TRUE(command.update_student(1, "Alex", "Petrov", 3));

    const Student* student = repository.find_student(1);

    ASSERT_NE(student, nullptr);

    EXPECT_EQ(student->name(), "Alex");
    EXPECT_EQ(student->surname(), "Petrov");
    EXPECT_EQ(student->year(), 3);

    EXPECT_FALSE(command.update_student(999, "Alex", "Petrov", 3));
}

// 9. Enrollment requires existing student and course

TEST(CommandServiceTest, EnrollmentIntegrity) {
    UniversityRepository repository;
    UniversityCommandService command(repository);

    EXPECT_FALSE(command.add_enrollment(1, 10));

    ASSERT_TRUE(command.add_student(std::make_unique<BudgetStudent>(1, "Ivan", "Ivanov", 2)));

    EXPECT_FALSE(command.add_enrollment(1, 10));

    ASSERT_TRUE(command.add_course(10, "Math", 72));

    EXPECT_FALSE(command.add_enrollment(999, 10));

    EXPECT_TRUE(command.add_enrollment(1, 10));
    EXPECT_FALSE(command.add_enrollment(1, 10));

    EXPECT_EQ(repository.enrollments().size(), 1u);
}

// 10. Cascade deletion

TEST(CommandServiceTest, CascadeStudentDeletion) {
    UniversityRepository repository;
    UniversityCommandService command(repository);

    ASSERT_TRUE(command.add_student(std::make_unique<BudgetStudent>(1, "Ivan", "Ivanov", 2)));

    ASSERT_TRUE(command.add_student(std::make_unique<BudgetStudent>(2, "Alex", "Petrov", 3)));

    ASSERT_TRUE(command.add_course(10, "Math", 72));
    ASSERT_TRUE(command.add_course(20, "OOP", 108));

    ASSERT_TRUE(command.add_enrollment(1, 10));
    ASSERT_TRUE(command.add_enrollment(1, 20));
    ASSERT_TRUE(command.add_enrollment(2, 10));

    ASSERT_TRUE(command.remove_student(1));

    EXPECT_EQ(repository.find_student(1), nullptr);
    EXPECT_EQ(repository.find_enrollment(1, 10), nullptr);
    EXPECT_EQ(repository.find_enrollment(1, 20), nullptr);

    EXPECT_NE(repository.find_student(2), nullptr);
    EXPECT_NE(repository.find_enrollment(2, 10), nullptr);

    EXPECT_NE(repository.find_course(10), nullptr);
    EXPECT_NE(repository.find_course(20), nullptr);

    EXPECT_EQ(repository.enrollments().size(), 1u);
}

// 11. Average grade

TEST(QueryServiceTest, CalculateAverageGrade) {
    UniversityRepository repository;
    UniversityCommandService command(repository);
    UniversityQueryService query(repository);

    ASSERT_TRUE(command.add_student(std::make_unique<BudgetStudent>(1, "Ivan", "Ivanov", 2)));

    EXPECT_FALSE(query.average_grade(1).has_value());

    ASSERT_TRUE(command.add_course(10, "Math", 72));
    ASSERT_TRUE(command.add_course(20, "OOP", 108));
    ASSERT_TRUE(command.add_course(30, "Physics", 72));

    ASSERT_TRUE(command.add_enrollment(1, 10));
    ASSERT_TRUE(command.add_enrollment(1, 20));
    ASSERT_TRUE(command.add_enrollment(1, 30));

    ASSERT_TRUE(command.set_grade(1, 10, Grade::Excellent));
    ASSERT_TRUE(command.set_grade(1, 20, Grade::Good));

    // Course 30 has no grade and must be ignored.

    const auto average = query.average_grade(1);

    ASSERT_TRUE(average.has_value());

    EXPECT_DOUBLE_EQ(average.value(), 4.5);
}

// 12. Top students

TEST(QueryServiceTest, TopStudents) {
    UniversityRepository repository;
    UniversityCommandService command(repository);
    UniversityQueryService query(repository);

    ASSERT_TRUE(command.add_course(10, "Math", 72));

    for (int id = 1; id <= 3; ++id) {
        ASSERT_TRUE(command.add_student(std::make_unique<BudgetStudent>(id, "Ivan", "Ivanov", 2)));

        ASSERT_TRUE(command.add_enrollment(id, 10));
    }

    ASSERT_TRUE(command.set_grade(1, 10, Grade::Good));
    ASSERT_TRUE(command.set_grade(2, 10, Grade::Excellent));
    ASSERT_TRUE(command.set_grade(3, 10, Grade::Satisfactory));

    const auto top = query.top_students(2);

    ASSERT_EQ(top.size(), 2u);

    EXPECT_EQ(top[0]->id(), 2);
    EXPECT_EQ(top[1]->id(), 1);

    EXPECT_TRUE(query.top_students(0).empty());
    EXPECT_EQ(query.top_students(10).size(), 3u);
}

// 13. Average grade criterion

TEST(CriterionTest, FindByAverageGrade) {
    UniversityRepository repository;
    UniversityCommandService command(repository);
    UniversityQueryService query(repository);

    ASSERT_TRUE(command.add_course(10, "Math", 72));

    for (int id = 1; id <= 3; ++id) {
        ASSERT_TRUE(command.add_student(std::make_unique<BudgetStudent>(id, "Ivan", "Ivanov", 2)));

        ASSERT_TRUE(command.add_enrollment(id, 10));
    }

    ASSERT_TRUE(command.set_grade(1, 10, Grade::Excellent));
    ASSERT_TRUE(command.set_grade(2, 10, Grade::Good));

    // Student 3 has no grade.

    AverageGradeCriterion criterion(4.5);

    const auto students = query.find_students(criterion);

    ASSERT_EQ(students.size(), 1u);

    EXPECT_EQ(students[0]->id(), 1);
    EXPECT_EQ(query.count_students(criterion), 1u);
}

// 14. Course criterion

TEST(CriterionTest, FindAndCountByCourse) {
    UniversityRepository repository;
    UniversityCommandService command(repository);
    UniversityQueryService query(repository);

    for (int id = 1; id <= 3; ++id) {
        ASSERT_TRUE(command.add_student(std::make_unique<BudgetStudent>(id, "Ivan", "Ivanov", 2)));
    }

    ASSERT_TRUE(command.add_course(10, "Math", 72));
    ASSERT_TRUE(command.add_course(20, "OOP", 108));

    ASSERT_TRUE(command.add_enrollment(1, 10));
    ASSERT_TRUE(command.add_enrollment(2, 10));
    ASSERT_TRUE(command.add_enrollment(3, 20));

    CourseCriterion criterion(10);

    const auto students = query.find_students(criterion);

    ASSERT_EQ(students.size(), 2u);

    EXPECT_EQ(students[0]->id(), 1);
    EXPECT_EQ(students[1]->id(), 2);

    EXPECT_EQ(query.count_students(criterion), 2u);
}

// 15. Remove students by criterion

TEST(CommandServiceTest, RemoveStudentsByCriterion) {
    UniversityRepository repository;
    UniversityCommandService command(repository);
    UniversityQueryService query(repository);

    for (int id = 1; id <= 3; ++id) {
        ASSERT_TRUE(command.add_student(std::make_unique<BudgetStudent>(id, "Ivan", "Ivanov", 2)));
    }

    ASSERT_TRUE(command.add_course(10, "Math", 72));
    ASSERT_TRUE(command.add_course(20, "OOP", 108));

    ASSERT_TRUE(command.add_enrollment(1, 10));
    ASSERT_TRUE(command.add_enrollment(2, 10));
    ASSERT_TRUE(command.add_enrollment(3, 20));

    CourseCriterion criterion(10);

    EXPECT_EQ(command.remove_students(criterion), 2u);

    EXPECT_EQ(query.find_student(1), nullptr);
    EXPECT_EQ(query.find_student(2), nullptr);
    EXPECT_NE(query.find_student(3), nullptr);

    EXPECT_EQ(query.find_enrollment(1, 10), nullptr);
    EXPECT_EQ(query.find_enrollment(2, 10), nullptr);
    EXPECT_NE(query.find_enrollment(3, 20), nullptr);

    EXPECT_EQ(query.students().size(), 1u);
    EXPECT_EQ(query.count_students(criterion), 0u);
}