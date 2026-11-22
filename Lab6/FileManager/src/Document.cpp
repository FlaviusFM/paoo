#include "Document.hpp"

Document::Document(const std::string& docTitle, int size)
    : title(docTitle), sizeKB(size) {
    std::cout << "[Document Ctor] Incarcat in memorie: '" << title
              << "' (" << sizeKB << " KB)\n";
}

Document::~Document() {
    std::cout << "[Document Dtor] Eliberat din memorie: '" << title << "'\n";
}

void Document::display(const std::string& context) const {
    std::cout << "  [" << context << "] Document: '" << title
              << "' (" << sizeKB << " KB)\n";
}

Document* createRawDocument(const std::string& title, int size) {
    return new Document(title, size);
}

std::unique_ptr<Document> createManagedDocument(const std::string& title, int size) {
    return std::make_unique<Document>(title, size);
}