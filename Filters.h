#pragma once
#include <string>
#include <vector>
#include "Review.h"

class ReviewDecorator {
protected:
    std::shared_ptr<ReviewDecorator> next;

public:
    virtual ~ReviewDecorator() = default;
    void setNext(std::shared_ptr<ReviewDecorator> nextDecorator);
    virtual void process(Review& review);
};

class ProfanityFilter : public ReviewDecorator {
    std::vector<std::string> stopWords = { "какашка", "блин", "тварь", "мат", "ублюдок", "фикалии", "цензура"};
public:
    void process(Review& review) override;
};

class LengthFilter : public ReviewDecorator {
public:
    void process(Review& review) override;
};

class Anonymizer : public ReviewDecorator {
public:
    void process(Review& review) override;
};

class Categorizer : public ReviewDecorator {
public:
    void process(Review& review) override;
};