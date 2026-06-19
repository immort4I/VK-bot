#pragma once

#include <string>
#include <cstdint>

class VKApi {
private:
    std::string accessToken;

public:
    VKApi();

    bool sendMessage(int64_t peerId, const std::string& text);

    bool createPost(int64_t groupId, const std::string& text);
};