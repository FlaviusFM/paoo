#include "FileHandleRAII.hpp"
#include <iostream>
#include <cstring>

void openFile(FileHandle* fh) {
    if (fh != nullptr) {
        fh->isOpen = true;
        std::cout << "  [OS API] openFile('" << fh->filename << "') -> DESCHIS\n";
    }
}

void closeFile(FileHandle* fh) {
    if (fh != nullptr) {
        if (!fh->isOpen) {
            std::cout << "  [OS API EROARE] DOUBLE CLOSE detectat pentru '"
                      << fh->filename << "'!\n";
            return;
        }
        fh->isOpen = false;
        std::cout << "  [OS API] closeFile('" << fh->filename << "') -> INCHIS\n";
    }
}

ExclusiveFileLock::ExclusiveFileLock(FileHandle* fh) : handlePtr(fh) {
    openFile(handlePtr);
}

ExclusiveFileLock::~ExclusiveFileLock() {
    closeFile(handlePtr);
}

SharedFileLock::SharedFileLock(FileHandle* fh)
    : handlePtr(fh, closeFile) {    //  Custom deleter
    openFile(handlePtr.get());
}

MovableFileLock::MovableFileLock(FileHandle* fh) : handlePtr(fh) {
    openFile(handlePtr);
}

MovableFileLock::~MovableFileLock() {
    if (handlePtr != nullptr) {
        closeFile(handlePtr);
    }
}

MovableFileLock::MovableFileLock(MovableFileLock&& rhs) noexcept
    : handlePtr(rhs.handlePtr) {
    rhs.handlePtr = nullptr;    //  Sursa nu va mai apela closeFile
}

MovableFileLock& MovableFileLock::operator=(MovableFileLock&& rhs) noexcept {
    if (this != &rhs) {
        if (handlePtr != nullptr) {
            closeFile(handlePtr);   //  Eliberm resursa veche Inainte de preluare
        }
        handlePtr = rhs.handlePtr;
        rhs.handlePtr = nullptr;
    }
    return *this;
}

DocumentBuffer::DocumentBuffer(const char* text) : data(nullptr), length(0) {
    if (text != nullptr) {
        length = std::strlen(text);
        data = new char[length + 1];
        std::strcpy(data, text);
    }
}

DocumentBuffer::~DocumentBuffer() {
    delete[] data;
}

DocumentBuffer::DocumentBuffer(const DocumentBuffer& rhs)
    : data(nullptr), length(rhs.length) {
    if (rhs.data != nullptr) {
        data = new char[length + 1];
        std::strcpy(data, rhs.data);
    }
}

DocumentBuffer& DocumentBuffer::operator=(const DocumentBuffer& rhs) {
    char* oldData = data;
    if (rhs.data != nullptr) {
        data = new char[rhs.length + 1];
        std::strcpy(data, rhs.data);
        length = rhs.length;
    } else {
        data = nullptr;
        length = 0;
    }
    delete[] oldData;
    return *this;
}

void DocumentBuffer::overwriteFirstChar(char c) {
    if (data != nullptr && length > 0) {
        data[0] = c;
    }
}

void DocumentBuffer::print(const std::string& label) const {
    std::cout << "  " << label << " -> '" << (data ? data : "")
              << "' (heap addr: " << static_cast<const void*>(data) << ")\n";
}