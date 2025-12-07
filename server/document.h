#ifndef TEXTEDITOR_DOCUMENT_H
#define TEXTEDITOR_DOCUMENT_H

#include <string>

class Document {
private:
    std::string text_;
public:
    Document();

    void insert(size_t pos, char c);
    void erase(size_t pos_from, size_t erase_count);

    const std::string& get_text() const;
    size_t size() const;

    void print() const;

};

#endif //TEXTEDITOR_DOCUMENT_H