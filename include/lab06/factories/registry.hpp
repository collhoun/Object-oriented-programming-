#pragma once

#include <functional>
#include <map>
#include <memory>
#include <string>

#include "criteria/student_criterion.hpp"
#include "entities/student.hpp"

using StudentFactory = std::function<std::unique_ptr<Student>()>;

using CriterionFactory = std::function<std::unique_ptr<StudentCriterion>()>;

using StudentRegistry = std::map<std::string, StudentFactory>;

using CriterionRegistry = std::map<std::string, CriterionFactory>;

StudentRegistry create_student_registry();

CriterionRegistry create_criterion_registry();