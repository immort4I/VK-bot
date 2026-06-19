#include "ReviewProcessor.h"
#include "ReviewState.h"
#include <iostream>

ReviewProcessor::ReviewProcessor() {
    auto profanity = std::make_shared<ProfanityFilter>();
    auto length = std::make_shared<LengthFilter>();
    auto anonym = std::make_shared<Anonymizer>();
    auto categorizer = std::make_shared<Categorizer>();

    profanity->setNext(length);
    length->setNext(anonym);
    anonym->setNext(categorizer);

    filterChain = profanity;
}

void ReviewProcessor::processIncomingMessage(const std::string& message, const std::string& vkUserId, int64_t peerId) {
    std::cout << "\n[Bot] Получено сообщение от " << vkUserId << std::endl;

    Review review(message, vkUserId);

    filterChain->process(review);

    if (review.getStatus() == "Отклонён") {
        vkApi.sendMessage(peerId, "Ваш отзыв был отклонён (нарушение правил).");
        return;
    }

    review.setState(std::make_shared<ModerationState>());
    int reviewId = db.saveReview(review);
    review.id = reviewId;

    vkApi.sendMessage(peerId, "Ваш анонимный отзыв принят и отправлен на модерацию!");

    std::cout << "[Bot] Отзыв #" << reviewId << " на модерацию." << std::endl;
}