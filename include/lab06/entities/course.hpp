#pragma once

#include <string>

class Course {
   private:
    int id_;
    std::string name_;
    int hours_;

    static void validate_id(int id);
    static void validate_name(const std::string& name);
    static void validate_hours(int hours);

   public:
    Course(int id, const std::string& name, int hours);

    Course(const Course&) = delete;
    Course& operator=(const Course&) = delete;

    Course(Course&&) noexcept = default;
    Course& operator=(Course&&) = delete;

    int id() const noexcept {
        return id_;
    }

    const std::string& name() const noexcept {
        return name_;
    }

    int hours() const noexcept {
        return hours_;
    }

    void set_name(const std::string& name);
    void set_hours(int hours);
};
