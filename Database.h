#pragma once

#include "Review.h"
#include <sqlite3.h>
#include <vector>
#include <map>

class Database {
private:
    sqlite3* db = nullptr;

public:
    Database();
    ~Database();

    bool init();

    int saveReview(Review& review);
    std::vector<Review> getPendingReviews();
    Review getReviewById(int id);
    bool updateStatus(int id, const std::string& status);

    std::map<ReviewCategory, int> getCategoryStats();
    int getTotalCount();
    double getAverageModerationTime();
};