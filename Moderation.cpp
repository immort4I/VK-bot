#include "Moderation.h"
#include "Category.h"
#include "Logger.h"
#include <iostream>

void Moderation::showPending()
{
    auto v = db.getPendingReviews();

    if (v.empty())
    {
        std::cout
            << "\n[МОДЕРАЦИЯ] Нет отзывов на модерации.\n";
        return;
    }

    std::cout
        << "\n===== ОТЗЫВЫ НА МОДЕРАЦИИ =====\n";

    for (auto& r : v)
    {
        std::cout
            << "ID: " << r.id
            << "\nКатегория: "
            << categoryToString(r.category)
            << "\nТекст: "
            << r.text
            << "\n-------------------------\n";
    }
}

void Moderation::showStats() {
    std::cout << "\n=== СТАТИСТИКА ===\n";
    std::cout << "Всего отзывов: " << db.getTotalCount() << "\n";

    for (auto& [c, n] : db.getCategoryStats()) {
        std::cout << categoryToString(c) << ": " << n << "\n";
    }

    std::cout << "Среднее время модерации: " << db.getAverageModerationTime() << " дней\n";
}

bool Moderation::approve(int id, int64_t groupId) {
    auto r = db.getReviewById(id);
    if (r.id == 0) return false;

    db.updateStatus(id, "Одобрен");
    publish(r, groupId);

    Logger::log("Approved review " + std::to_string(id));
    return true;
}

bool Moderation::reject(int id) {
    db.updateStatus(id, "Отклонён");
    Logger::log("Rejected review " + std::to_string(id));
    return true;
}

void Moderation::publish(const Review& r, int64_t groupId) {
    vk.createPost(
        groupId,
        "Анонимный отзыв:\n\n" + r.text
    );
}