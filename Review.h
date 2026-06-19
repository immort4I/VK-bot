#pragma once
#include <string>
#include <memory>
#include <chrono>

enum class ReviewCategory { Praise, Complaint, Suggestion, Question, Undefined };

class ReviewState;

class Review {
public:
    int id = 0;
    std::string text;
    std::string userVkId;
    ReviewCategory category = ReviewCategory::Undefined;
    std::string status;
    std::chrono::system_clock::time_point createdAt;
    std::chrono::system_clock::time_point moderatedAt;

    std::shared_ptr<ReviewState> currentState;

    Review(const std::string& msg, const std::string& vkId);

    void setState(std::shared_ptr<ReviewState> state);
    void process();
    std::string getStatus() const;
};