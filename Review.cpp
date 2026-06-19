#include "Review.h"
#include "ReviewState.h"
#include <iostream>

Review::Review(const std::string& msg, const std::string& vkId)
    : text(msg), userVkId(vkId), createdAt(std::chrono::system_clock::now()) {
    currentState = std::make_shared<NewState>();
    status = "Новый";
}

void Review::setState(std::shared_ptr<ReviewState> state) {
    currentState = state;
    status = state->getName();
    std::cout << "[Review] Переход в состояние: " << status << std::endl;
}

void Review::process() {
    currentState->handle(*this);
}

std::string Review::getStatus() const {
    return status;
}