#include "lab06/entities/contract_student.hpp"

#include <stdexcept>

ContractStudent::ContractStudent(int id, const std::string& name, const std::string& surname,
                                 int year, int tuition_fee, int contract_end_year)
    : Student(id, name, surname, year),
      tuition_fee_(tuition_fee),
      contract_end_year_(contract_end_year) {
    validate_tuition_fee(tuition_fee_);
    validate_contract_end_year(contract_end_year_);
}

void ContractStudent::validate_tuition_fee(int tuition_fee) {
    if (tuition_fee <= 0) {
        throw std::invalid_argument("Tuition fee must be positive");
    }
}

void ContractStudent::validate_contract_end_year(int year) {
    if (year < 2000 || year > 9999) {
        throw std::invalid_argument("Invalid contract end year");
    }
}

void ContractStudent::set_tuition_fee(int tuition_fee) {
    validate_tuition_fee(tuition_fee);
    tuition_fee_ = tuition_fee;
}

void ContractStudent::set_contract_end_year(int year) {
    validate_contract_end_year(year);
    contract_end_year_ = year;
}