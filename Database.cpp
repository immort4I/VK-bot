#include "Database.h"
#include <iostream>

Database::Database() { init(); }

Database::~Database() {
    if (db) sqlite3_close(db);
}

bool Database::init() {
    if (sqlite3_open("reviews.db", &db) != SQLITE_OK) {
        std::cerr << "DB error\n";
        return false;
    }

    const char* sql =
        "CREATE TABLE IF NOT EXISTS reviews ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "text TEXT,"
        "user_vk_id TEXT,"
        "category INTEGER,"
        "status TEXT,"
        "created_at TEXT DEFAULT CURRENT_TIMESTAMP,"
        "moderated_at TEXT"
        ");";

    sqlite3_exec(db, sql, nullptr, nullptr, nullptr);
    return true;
}

int Database::saveReview(Review& review) {
    const char* sql =
        "INSERT INTO reviews(text,user_vk_id,category,status,created_at)"
        " VALUES(?,?,?,?,datetime('now'));";

    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);

    sqlite3_bind_text(stmt, 1, review.text.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, review.userVkId.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 3, (int)review.category);
    sqlite3_bind_text(stmt, 4, review.status.c_str(), -1, SQLITE_TRANSIENT);

    sqlite3_step(stmt);

    int id = sqlite3_last_insert_rowid(db);
    sqlite3_finalize(stmt);

    return id;
}

std::vector<Review> Database::getPendingReviews() {
    std::vector<Review> res;

    const char* sql =
        "SELECT id,text,category,status FROM reviews WHERE status='На модерации';";

    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Review r("", "");

        r.id = sqlite3_column_int(stmt, 0);
        r.text = (char*)sqlite3_column_text(stmt, 1);
        r.category = (ReviewCategory)sqlite3_column_int(stmt, 2);
        r.status = (char*)sqlite3_column_text(stmt, 3);

        res.push_back(r);
    }

    sqlite3_finalize(stmt);
    return res;
}

Review Database::getReviewById(int id) {
    Review r("", "");

    const char* sql =
        "SELECT id,text,category,status FROM reviews WHERE id=?;";

    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);

    sqlite3_bind_int(stmt, 1, id);

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        r.id = sqlite3_column_int(stmt, 0);
        r.text = (char*)sqlite3_column_text(stmt, 1);
        r.category = (ReviewCategory)sqlite3_column_int(stmt, 2);
        r.status = (char*)sqlite3_column_text(stmt, 3);
    }

    sqlite3_finalize(stmt);
    return r;
}

bool Database::updateStatus(int id, const std::string& status) {
    const char* sql =
        "UPDATE reviews SET status=?, moderated_at=datetime('now') WHERE id=?;";

    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);

    sqlite3_bind_text(stmt, 1, status.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, id);

    bool ok = sqlite3_step(stmt) == SQLITE_DONE;
    sqlite3_finalize(stmt);

    return ok;
}

// STATISTICS
std::map<ReviewCategory, int> Database::getCategoryStats() {
    std::map<ReviewCategory, int> m;

    const char* sql = "SELECT category,COUNT(*) FROM reviews GROUP BY category;";
    sqlite3_stmt* stmt;

    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        m[(ReviewCategory)sqlite3_column_int(stmt, 0)] =
            sqlite3_column_int(stmt, 1);
    }

    sqlite3_finalize(stmt);
    return m;
}

int Database::getTotalCount() {
    const char* sql = "SELECT COUNT(*) FROM reviews;";
    sqlite3_stmt* stmt;

    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_step(stmt);

    int c = sqlite3_column_int(stmt, 0);

    sqlite3_finalize(stmt);
    return c;
}

double Database::getAverageModerationTime() {
    const char* sql =
        "SELECT AVG(julianday(moderated_at)-julianday(created_at)) FROM reviews;";

    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_step(stmt);

    double v = sqlite3_column_double(stmt, 0);

    sqlite3_finalize(stmt);
    return v;
}