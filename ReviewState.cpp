#include "ReviewState.h"
#include <iostream>

void NewState::handle(Review& review) {
    std::cout << "[State] Новый отзыв ? обработка." << std::endl;
}

void ModerationState::handle(Review& review) {
    std::cout << "[State] На модерации." << std::endl;
}

void ApprovedState::handle(Review& review) {
    std::cout << "[State] Одобрен." << std::endl;
}

void RejectedState::handle(Review& review) {
    std::cout << "[State] Отклонён." << std::endl;
}

std::string NewState::getName() const { return "Новый"; }
std::string ModerationState::getName() const { return "На модерации"; }
std::string ApprovedState::getName() const { return "Одобрен"; }
std::string RejectedState::getName() const { return "Отклонён"; }