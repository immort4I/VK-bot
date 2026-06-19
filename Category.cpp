#include "Category.h"

std::string categoryToString(ReviewCategory cat) {
    switch (cat) {
    case ReviewCategory::Praise:     return "Похвала";
    case ReviewCategory::Complaint:  return "Жалоба";
    case ReviewCategory::Suggestion: return "Предложение";
    case ReviewCategory::Question:   return "Вопрос";
    default:                         return "Не определено";
    }
}