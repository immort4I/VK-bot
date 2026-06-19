#pragma once
#include <memory>
#include "Review.h"
#include "Filters.h"
#include "Database.h"
#include "VKApi.h"

class ReviewProcessor {
private:
    std::shared_ptr<ReviewDecorator> filterChain;
    Database db;
    VKApi vkApi;

public:
    ReviewProcessor();
    void processIncomingMessage(const std::string& message, const std::string& vkUserId, int64_t peerId);
};