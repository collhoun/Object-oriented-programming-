#pragma once

#include "student.hpp"

class ContractStudent final : public Student {
   private:
    int tuition_fee_;
    int contract_end_year_;

    static void validate_tuition_fee(int tuition_fee);
    static void validate_contract_end_year(int year);

   public:
    ContractStudent(int id, const std::string& name, const std::string& surname, int year,
                    int tuition_fee, int contract_end_year);

    int tuition_fee() const noexcept override {
        return tuition_fee_;
    }

    int contract_end_year() const noexcept {
        return contract_end_year_;
    }

    bool is_eligible_for_scholarship(bool) const noexcept override {
        return false;
    }

    void set_tuition_fee(int tuition_fee);
    void set_contract_end_year(int year);
};