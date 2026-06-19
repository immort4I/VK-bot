#pragma once
#include "Database.h"
#include "VKApi.h"

class Moderation {
    Database db;
    VKApi vk;

public:
    void showPending();
    void showStats();

    bool approve(int id, int64_t groupId);
    bool reject(int id);

    void publish(const Review& r, int64_t groupId);
};