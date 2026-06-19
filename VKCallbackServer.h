#pragma once
#include <string>
#include "ReviewProcessor.h"

class VKCallbackServer {
private:
    std::string accessToken;
    std::string confirmCode;
    int64_t groupId = 0;

public:
    ReviewProcessor processor;

    VKCallbackServer(const std::string& token, const std::string& confirm, int64_t group);

    std::string handleCallback(const std::string& jsonData);
    bool start(int port = 8080);
};