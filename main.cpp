#include <iostream>
#include "VKCallbackServer.h"
#include "BotFacade.h"
#include <thread>
#include <windows.h>

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    std::string token = "vk1.a.eC6B1MwozrS97mdJAyxHRqSGIrN-x5eYcd8-yi11P7S19LYy0UvRG7eksKoMMq8UiWn-rsLLGR8KW2prAkay5rVYUwQPGkjuvt3Q6M9rkmK0LRNIzrAPsSaOeM7mOhPXLMboY8qZE0XGzHqqBpv7YkiHhRtNx0wZ_4Et_iBKsuexA_kG3GLGvqFO01dYj0WIFOQ8f0PEbaaCxgpaPlyzOQ";
    std::string confirm = "3e9a04b4";
    int64_t groupId = 238723561;

    BotFacade bot;    

    VKCallbackServer server(token, confirm, groupId);

    std::thread t([&] {
        server.start(8080);
        });
    t.detach();

    std::cout << "BOT STARTED\n";
    std::cout << "\n===== КОМАНДЫ =====\n";
    std::cout << "/pending           - показать отзывы на модерации\n";
    std::cout << "/approve ID        - одобрить отзыв\n";
    std::cout << "/reject ID         - отклонить отзыв\n";
    std::cout << "/stats             - статистика\n";
    std::cout << "/help              - показать команды\n";
    std::cout << "===================\n\n";

    while (true) {
        std::string cmd;
        std::getline(std::cin, cmd);

        if (cmd == "/pending")
        {
            bot.pending();
        }
        else if (cmd == "/stats")
        {
            bot.stats();
        }
        else if (cmd == "/help")
        {
            std::cout << "\n===== КОМАНДЫ =====\n";
            std::cout << "/pending           - показать отзывы на модерации\n";
            std::cout << "/approve ID        - одобрить отзыв\n";
            std::cout << "/reject ID         - отклонить отзыв\n";
            std::cout << "/stats             - статистика\n";
            std::cout << "/help              - показать команды\n";
            std::cout << "===================\n\n";
        }

        else if (cmd.find("/approve") == 0) {
            bot.approve(std::stoi(cmd.substr(9)), groupId);
        }
        else if (cmd.find("/reject") == 0) {
            bot.reject(std::stoi(cmd.substr(8)));
        }
    }
}