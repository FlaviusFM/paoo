#ifndef FILE_HANDLE_RAII_HPP
#define FILE_HANDLE_RAII_HPP

#include <string>
#include <memory>
#include <cstddef>

struct FileHandle {
    std::string filename;
    bool isOpen;

    explicit FileHandle(const std::string& name)
        : filename(name), isOpen(false) {}
};

void openFile(FileHandle* fh);
void closeFile(FileHandle* fh);

// =========================================================================
// STRATEGIA 1 (Item 14): INTERZICEREA COPIERII
// =========================================================================
class ExclusiveFileLock {
private:
    FileHandle* handlePtr;

public:
    explicit ExclusiveFileLock(FileHandle* fh);
    ~ExclusiveFileLock();

    //  Interzicem copierea: doua obiecte nu trebuie sa inchida acelasi fisier de doua ori
    ExclusiveFileLock(const ExclusiveFileLock&) = delete;
    ExclusiveFileLock& operator=(const ExclusiveFileLock&) = delete;
};

// =========================================================================
// STRATEGIA 2 (Item 14): REFERENCE COUNTING
// =========================================================================
class SharedFileLock {
private:
    //  Folosim std::shared_ptr cu custom deleter 'closeFile' in loc de delete
    std::shared_ptr<FileHandle> handlePtr;

public:
    explicit SharedFileLock(FileHandle* fh);

    //  Copy ctor, copy assignment si destructorul generate de compilator
    //  sunt corecte aici: copia partajeaza contorul, iar ultima copie apeleaza closeFile.
    long getOwnerCount() const { return handlePtr.use_count(); }
};

// =========================================================================
// STRATEGIA 3 (Item 14): TRANSFER DE PROPRIETATE
// =========================================================================
class MovableFileLock {
private:
    FileHandle* handlePtr;

public:
    explicit MovableFileLock(FileHandle* fh);
    ~MovableFileLock();

    //  Nu permitem copierea
    MovableFileLock(const MovableFileLock&) = delete;
    MovableFileLock& operator=(const MovableFileLock&) = delete;

    //  Permitem transferul explicit al proprietatii prin std::move
    MovableFileLock(MovableFileLock&& rhs) noexcept;
    MovableFileLock& operator=(MovableFileLock&& rhs) noexcept;

    bool ownsHandle() const { return handlePtr != nullptr; }
};

// =========================================================================
// STRATEGIA 4 (Item 14): DEEP COPY
// =========================================================================
class DocumentBuffer {
private:
    char* data;
    std::size_t length;

public:
    explicit DocumentBuffer(const char* text);
    ~DocumentBuffer();

    //  Deep copy: duplica integral memoria de pe heap
    DocumentBuffer(const DocumentBuffer& rhs);
    DocumentBuffer& operator=(const DocumentBuffer& rhs);

    void overwriteFirstChar(char c);
    void print(const std::string& label) const;
};

#endif