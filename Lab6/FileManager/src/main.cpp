#include "Document.hpp"
#include "FileHandleRAII.hpp"
#include <iostream>
#include <memory>
#include <vector>
#include <stdexcept>
#include <utility>

//  Item 13
void processDocumentSafely(bool simulateError) {
    std::unique_ptr<Document> doc(createRawDocument("Raport_Financiar.pdf", 420));
    doc->display("Procesare in curs");

    if (simulateError) {
        throw std::runtime_error("Eroare la exportul PDF!");
    }
}

void demoItem13() {
    std::cout << "=========================================================\n";
    std::cout << "ITEM 13: FOLOSIREA OBIECTELOR PENTRU RESURSE (RAII)\n";
    std::cout << "=========================================================\n";

    std::cout << "\n--- 1. Protectie la exceptii (zero memory leaks) ---\n";
    try {
        processDocumentSafely(true);
    } catch (const std::exception& e) {
        std::cout << "Exceptie prinsa: " << e.what()
                  << " (Documentul a fost deja eliberat automat!)\n";
    }

    std::cout << "\n--- 2. std::unique_ptr (proprietate unica + std::move) ---\n";
    {
        auto doc1 = createManagedDocument("Contract_Exclusive.docx", 180);
        auto doc2 = std::move(doc1); // Transfer explicit de proprietate

        std::cout << "Dupa std::move -> doc1 este "
                  << (doc1 == nullptr ? "nullptr" : "valid") << "\n";
        doc2->display("Noul proprietar doc2");
    }

    std::cout << "\n--- 3. std::shared_ptr (proprietate partajata / ref count) ---\n";
    {
        auto previewDoc = std::make_shared<Document>("Prezentare_Shared.pptx", 1250);
        std::cout << "use_count initial: " << previewDoc.use_count() << "\n";

        {
            auto exportDoc = previewDoc; // Ambele partajează resursa
            std::cout << "use_count dupa copiere (preview + export): "
                      << previewDoc.use_count() << "\n";
            exportDoc->display("Modul Export");
        }

        std::cout << "use_count dupa iesirea modulului Export: "
                  << previewDoc.use_count() << "\n";
    }

    std::cout << "\n--- 4. Buffere dinamice (std::vector / std::unique_ptr<T[]>) ---\n";
    std::vector<char> byteCache = {'P', 'D', 'F', '\0'};
    std::unique_ptr<char[]> rawArray(new char[4]{'T', 'X', 'T', '\0'});
    std::cout << "Vector: " << byteCache.data()
              << " | unique_ptr<char[]>: " << rawArray.get() << "\n";
}

void demoItem14() {
    std::cout << "\n=========================================================\n";
    std::cout << "ITEM 14: POLITICI DE COPIERE IN CLASE RAII\n";
    std::cout << "=========================================================\n";

    std::cout << "\n--- Strategia 1: Interzicerea copierii (ExclusiveFileLock) ---\n";
    {
        FileHandle fh1("config.ini");
        ExclusiveFileLock lock1(&fh1);
        std::cout << "  Acces exclusiv activ (copierea e interzisa prin '= delete').\n";
    }

    std::cout << "\n--- Strategia 2: Reference Counting (SharedFileLock + custom deleter) ---\n";
    {
        FileHandle fh2("shared_log.txt");
        SharedFileLock lockA(&fh2);
        std::cout << "  Proprietari activi: " << lockA.getOwnerCount() << "\n";
        {
            SharedFileLock lockB(lockA);
            std::cout << "  Proprietari dupa copiere: " << lockA.getOwnerCount() << "\n";
        }
        std::cout << "  Dupa iesirea lui lockB, proprietari ramasi: "
                  << lockA.getOwnerCount() << "\n";
    }

    std::cout << "\n--- Strategia 3: Transfer de proprietate (MovableFileLock) ---\n";
    {
        FileHandle fh3("temp_export.csv");
        MovableFileLock mLock1(&fh3);
        MovableFileLock mLock2 = std::move(mLock1);

        std::cout << "  mLock1 mai detine fisierul? " << (mLock1.ownsHandle() ? "DA" : "NU") << "\n";
        std::cout << "  mLock2 detine fisierul?     " << (mLock2.ownsHandle() ? "DA" : "NU") << "\n";
    }

    std::cout << "\n--- Strategia 4: Deep Copy (DocumentBuffer - memorie pe heap) ---\n";
    {
        DocumentBuffer buf1("Original");
        DocumentBuffer buf2 = buf1;
        buf2.overwriteFirstChar('X');

        buf1.print("buf1 (ramane intact)");
        buf2.print("buf2 (copie independenta)");
    }
}

int main() {
    demoItem13();
    demoItem14();
    return 0;
}