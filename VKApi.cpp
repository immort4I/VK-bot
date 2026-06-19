
#include "VKApi.h"
#include <curl/curl.h>
#include <iostream>
#include <sstream>
#include <chrono>
#include <Windows.h>

    std::string cp1251_to_utf8(const std::string& str)
    {
        if (str.empty())
            return "";

        int wlen = MultiByteToWideChar(
            1251,
            0,
            str.c_str(),
            -1,
            nullptr,
            0
        );

        std::wstring wstr(wlen, 0);

        MultiByteToWideChar(
            1251,
            0,
            str.c_str(),
            -1,
            &wstr[0],
            wlen
        );

        int len = WideCharToMultiByte(
            CP_UTF8,
            0,
            wstr.c_str(),
            -1,
            nullptr,
            0,
            nullptr,
            nullptr
        );

        std::string utf8(len, 0);

        WideCharToMultiByte(
            CP_UTF8,
            0,
            wstr.c_str(),
            -1,
            &utf8[0],
            len,
            nullptr,
            nullptr
        );

        return utf8;
    }

    VKApi::VKApi()
    {
        accessToken = "vk1.a.eC6B1MwozrS97mdJAyxHRqSGIrN - x5eYcd8 - yi11P7S19LYy0UvRG7eksKoMMq8UiWn - rsLLGR8KW2prAkay5rVYUwQPGkjuvt3Q6M9rkmK0LRNIzrAPsSaOeM7mOhPXLMboY8qZE0XGzHqqBpv7YkiHhRtNx0wZ_4Et_iBKsuexA_kG3GLGvqFO01dYj0WIFOQ8f0PEbaaCxgpaPlyzOQ";
    }

    bool VKApi::sendMessage(
        int64_t peerId,
        const std::string& text)
    {
        CURL* curl = curl_easy_init();

        if (!curl)
            return false;

        std::string response;

        std::string utf8Text =
            cp1251_to_utf8(text);

        char* escapedText =
            curl_easy_escape(
                curl,
                utf8Text.c_str(),
                (int)utf8Text.size()
            );

        std::string postFields =
            "peer_id=" + std::to_string(peerId) +
            "&message=" + escapedText +
            "&random_id=" + std::to_string(
                std::chrono::system_clock::now()
                .time_since_epoch()
                .count()
            ) +
            "&access_token=" + accessToken +
            "&v=5.199";

        curl_easy_setopt(
            curl,
            CURLOPT_URL,
            "https://api.vk.com/method/messages.send"
        );

        curl_easy_setopt(
            curl,
            CURLOPT_POSTFIELDS,
            postFields.c_str()
        );

        curl_easy_setopt(
            curl,
            CURLOPT_WRITEFUNCTION,
            +[](char* ptr,
                size_t size,
                size_t nmemb,
                std::string* data)
            {
                data->append(ptr, size * nmemb);
                return size * nmemb;
            }
        );

        curl_easy_setopt(
            curl,
            CURLOPT_WRITEDATA,
            &response
        );

        CURLcode res =
            curl_easy_perform(curl);

        if (response.find("\"response\"") != std::string::npos)
        {
            std::cout
                << "[VK API] Сообщение успешно отправлено."
                << std::endl;
        }
        else
        {
            std::cout
                << "[VK API ERROR] "
                << response
                << std::endl;
        }

        curl_free(escapedText);

        curl_easy_cleanup(curl);

        return
            res == CURLE_OK &&
            response.find("\"error\"")
            == std::string::npos;
    }

    bool VKApi::createPost(
        int64_t groupId,
        const std::string& text)
    {
        CURL* curl = curl_easy_init();
           
        if (!curl)
            return false;

        std::string response;

        std::string utf8Text =
            cp1251_to_utf8(text);

        char* escapedText =
            curl_easy_escape(
                curl,
                utf8Text.c_str(),
                (int)utf8Text.size()
            );

        std::string postFields =
            "owner_id=-" + std::to_string(groupId) +
            "&message=" + escapedText +
            "&from_group=1" +
            "&access_token=" + accessToken +
            "&v=5.199";

        curl_easy_setopt(
            curl,
            CURLOPT_URL,
            "https://api.vk.com/method/wall.post"
        );

        curl_easy_setopt(
            curl,
            CURLOPT_POSTFIELDS,
            postFields.c_str()
        );

        curl_easy_setopt(
            curl,
            CURLOPT_WRITEFUNCTION,
            +[](char* ptr,
                size_t size,
                size_t nmemb,
                std::string* data)
            {
                data->append(ptr, size * nmemb);
                return size * nmemb;
            }
        );

        curl_easy_setopt(
            curl,
            CURLOPT_WRITEDATA,
            &response
        );

        CURLcode res =
            curl_easy_perform(curl);

        if (response.find("\"response\"") != std::string::npos)
        {
            std::cout
                << "[VK API] Пост опубликован."
                << std::endl;
        }
        else
        {
            std::cout
                << "[VK API ERROR] "
                << response
                << std::endl;
        }

        curl_free(escapedText);

        curl_easy_cleanup(curl);

        return
            res == CURLE_OK &&
            response.find("\"error\"")
            == std::string::npos;
    }