#ifndef DOCUMENT_HPP
#define DOCUMENT_HPP

#include <string>
#include <iostream>
#include <memory>

class Document {
private:
    std::string title;
    int sizeKB;

public:
    Document(const std::string& docTitle, int size);
    ~Document();

    void display(const std::string& context) const;
    std::string getTitle() const { return title; }
};

//  Funcție factory
Document* createRawDocument(const std::string& title, int size);

//  Factory modern care preda imediat resursa catre un smart pointer
std::unique_ptr<Document> createManagedDocument(const std::string& title, int size);

#endif