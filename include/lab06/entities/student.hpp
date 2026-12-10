#pragma once

#include <string>

class Student {
   private:
    int id_;
    std::string name_;
    std::string surname_;
    int year_;

    static void validate_id(int id);
    static void validate_year(int year);
    static void validate_name(const std::string& name);

   public:
    Student(int id, const std::string& name, const std::string& surname, int year);

    virtual ~Student() = default;

    Student(const Student&) = delete;
    Student& operator=(const Student&) = delete;
    Student(Student&&) = delete;
    Student& operator=(Student&&) = delete;

    int id() const noexcept {
        return id_;
    }

    int year() const noexcept {
        return year_;
    }

    const std::string& name() const noexcept {
        return name_;
    }

    const std::string& surname() const noexcept {
        return surname_;
    }

    void set_name(const std::string& name);
    void set_surname(const std::string& surname);
    void set_year(int year);

    void promote_to_next_year();

    virtual int tuition_fee() const noexcept = 0;

    virtual bool is_eligible_for_scholarship(bool has_good_academic_standing) const noexcept = 0;
};