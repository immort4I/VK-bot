#pragma once
#include <string>
#include "Review.h"

class ReviewState {
public:
    virtual ~ReviewState() = default;
    virtual void handle(Review& review) = 0;
    virtual std::string getName() const = 0;
};

class NewState : public ReviewState {
public:
    void handle(Review& review) override;
    std::string getName() const override;
};

class ModerationState : public ReviewState {
public:
    void handle(Review& review) override;
    std::string getName() const override;
};

class ApprovedState : public ReviewState {
public:
    void handle(Review& review) override;
    std::string getName() const override;
};

class RejectedState : public ReviewState {
public:
    void handle(Review& review) override;
    std::string getName() const override;
};