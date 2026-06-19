#include "Filters.h"
#include "ReviewState.h"
#include <iostream>
#include <algorithm>
#include <cctype>
#include <memory>
#include "Category.h"

void ReviewDecorator::setNext(std::shared_ptr<ReviewDecorator> nextDecorator) {
    next = nextDecorator;
}

void ReviewDecorator::process(Review& review) {
    if (next) next->process(review);
}

void ProfanityFilter::process(Review& review) {
    std::string lower = review.text;
    std::string lowerText = review.text;

    for (const auto& word : stopWords) {
        if (lowerText.find(word) != std::string::npos) {
            std::cout << "[Фильтр] Обнаружена нецензурная лексика! Сообщение заблокировано." << std::endl;
            review.setState(std::make_shared<RejectedState>());
            return;
        }
    }
    std::cout << "[Фильтр] Нецензурная лексика не обнаружена." << std::endl;
    ReviewDecorator::process(review);
}

void LengthFilter::process(Review& review) {
    if (review.text.length() < 5) {
        std::cout << "[Фильтр] Отзыв слишком короткий!" << std::endl;
        review.setState(std::make_shared<RejectedState>());
        return;
    }
    ReviewDecorator::process(review);
}

void Anonymizer::process(Review& review) {
    review.userVkId = "[АНОНИМ]";
    std::cout << "[Анонимизатор] Отзыв анонимизирован." << std::endl;
    ReviewDecorator::process(review);
}

void Categorizer::process(Review& review)
{
    std::string text = review.text;

    std::string lower;
    lower.reserve(text.size());

    for (unsigned char c : text)
        lower += std::tolower(c);

    if (lower.find("спасибо") != std::string::npos ||
        lower.find("отлич") != std::string::npos ||
        lower.find("хорош") != std::string::npos ||
        lower.find("супер") != std::string::npos)
    {
        review.category = ReviewCategory::Praise;
    }
    else if (lower.find("плох") != std::string::npos ||
        lower.find("ужас") != std::string::npos ||
        lower.find("не нравится") != std::string::npos)
    {
        review.category = ReviewCategory::Complaint;
    }
    else if (lower.find("предлага") != std::string::npos ||
        lower.find("можно") != std::string::npos ||
        lower.find("давайте") != std::string::npos)
    {
        review.category = ReviewCategory::Suggestion;
    }
    else if (lower.find("как") != std::string::npos ||
        lower.find("что") != std::string::npos ||
        lower.find("где") != std::string::npos ||
        lower.find("когда") != std::string::npos)
    {
        review.category = ReviewCategory::Question;
    }
    else
    {
        review.category = ReviewCategory::Undefined;
    }

    std::cout << "[Категоризатор] Категория: "
        << categoryToString(review.category)
        << std::endl;

    ReviewDecorator::process(review);
}