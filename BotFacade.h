#pragma once
#include "ReviewProcessor.h"
#include "Moderation.h"

class BotFacade {
    ReviewProcessor processor;
    Moderation mod;

public:
    void message(const std::string& m, const std::string& u, int64_t p) {
        processor.processIncomingMessage(m, u, p);
    }

    void pending() { mod.showPending(); }
    void stats() { mod.showStats(); }
    void approve(int id, int64_t g) { mod.approve(id, g); }
    void reject(int id) { mod.reject(id); }
};