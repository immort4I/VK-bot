#include "VKCallbackServer.h"

#include <iostream>

#include "httplib.h"
#include <nlohmann/json.hpp>

using json = nlohmann::json;

VKCallbackServer::VKCallbackServer(
    const std::string& token,
    const std::string& confirm,
    int64_t group)
    : accessToken(token),
    confirmCode(confirm),
    groupId(group) {
}

std::string VKCallbackServer::handleCallback(const std::string& jsonData) {

    try {

        json j = json::parse(jsonData);

        if (j.contains("type")) {

            std::string type = j["type"];

            if (type == "confirmation") {
                return confirmCode;
            }

            if (type != "message_new")
            {
                return "ok";
            }

            if (type == "message_new") {

                auto msg = j["object"]["message"];

                std::string text = msg.value("text", "");

                int len = MultiByteToWideChar(
                    CP_UTF8,
                    0,
                    text.c_str(),
                    -1,
                    NULL,
                    0
                );

                std::wstring wstr(len, 0);

                MultiByteToWideChar(
                    CP_UTF8,
                    0,
                    text.c_str(),
                    -1,
                    &wstr[0],
                    len
                );

                len = WideCharToMultiByte(
                    1251,
                    0,
                    wstr.c_str(),
                    -1,
                    NULL,
                    0,
                    NULL,
                    NULL
                );

                std::string cp1251(len, 0);

                WideCharToMultiByte(
                    1251,
                    0,
                    wstr.c_str(),
                    -1,
                    &cp1251[0],
                    len,
                    NULL,
                    NULL
                );

                text = cp1251;

                std::string userId =
                    std::to_string(
                        msg.value("from_id", 0LL));

                int64_t peerId =
                    msg.value("peer_id", 0LL);

                if (!text.empty()) {

                    processor.processIncomingMessage(
                        text,
                        userId,
                        peerId
                    );
                }
            }
        }

        return "ok";
    }
    catch (std::exception& ex) {

        std::cout << "Ошибка JSON: "
            << ex.what() << std::endl;

        return "ok";
    }
}

bool VKCallbackServer::start(int port) {

    httplib::Server svr;

    svr.Post("/", [&](const httplib::Request& req,
        httplib::Response& res) {

            std::string response =
                handleCallback(req.body);

            res.set_content(response, "text/plain");
        });

    std::cout << "\n[SERVER] Сервер запущен:\n";
    std::cout << "http://localhost:" << port << "\n\n";

    svr.listen("0.0.0.0", port);

    return true;
}