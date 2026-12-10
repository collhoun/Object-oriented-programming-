#include "lab06/entities/course.hpp"

#include <stdexcept>

Course::Course(int id, const std::string& name, int hours) : id_(id), name_(name), hours_(hours) {
    validate_id(id_);
    validate_name(name_);
    validate_hours(hours_);
}

void Course::validate_id(int id) {
    if (id <= 0) {
        throw std::invalid_argument("Course ID must be positive");
    }
}

void Course::validate_name(const std::string& name) {
    if (name.find_first_not_of(" \t\n\r\f\v") == std::string::npos) {
        throw std::invalid_argument("Course name must not be empty");
    }
}

void Course::validate_hours(int hours) {
    if (hours <= 0) {
        throw std::invalid_argument("Course hours must be positive");
    }
}

void Course::set_name(const std::string& name) {
    validate_name(name);
    name_ = name;
}

void Course::set_hours(int hours) {
    validate_hours(hours);
    hours_ = hours;
}