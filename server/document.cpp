#include "document.h"
#include <iostream>

//On document initialization the text should be blank
Document::Document() : text_("") {}
//Insert the text to the text at specified position (in case if the position is not after the text)
void Document::insert(size_t pos, char c) {
    if (pos <= text_.size()) {
        text_.insert(pos,1,c);
    }
}

void Document::erase(size_t pos_from, size_t erase_count=1) {
    if (pos_from <= text_.size()) {
        text_.erase(pos_from, erase_count);
    }
}

const std::string& Document::get_text() const {
    return text_;
}

size_t Document::size() const {
    return text_.size();
}

void Document::print() const {
    std::cout << "Document content: " << get_text() << std::endl;
}

