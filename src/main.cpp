#include "factories/registry.hpp"
#include "repositories/university_repository.hpp"
#include "services/university_command_service.hpp"
#include "services/university_query_service.hpp"
#include "ui/console_menu.hpp"

int main() {
    UniversityRepository repository;

    UniversityCommandService command(repository);
    UniversityQueryService query(repository);

    const auto student_registry = create_student_registry();
    const auto criterion_registry = create_criterion_registry();

    ConsoleMenu menu(command, query, student_registry, criterion_registry);

    menu.run();

    return 0;
}