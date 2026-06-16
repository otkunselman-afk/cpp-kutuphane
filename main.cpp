#include <iostream>
#include <string>
#include <vector>
#include <limits>

#ifdef _WIN32
#include <conio.h>
#else
#include <termios.h>
#include <unistd.h>
#endif

struct Book {
    int id;
    std::string title;
    std::string author;
    bool isBorrowed;
};

void clearScreen() {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}

#ifdef _WIN32
int getChar() {
    return _getch();
}
#else
int getChar() {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}
#endif

void showMenu(int selected) {
    std::cout << "\nKutuphaneye Hosgeldiniz!\n";
    std::cout << "Ok tuslariyla gezin ve Enter ile secin.\n\n";
    const std::vector<std::string> options = {
        "Kitap ekle",
        "Kitaplari listele",
        "Kitap odunc al",
        "Kitap iade et",
        "Cikis"
    };

    for (int i = 0; i < static_cast<int>(options.size()); ++i) {
        if (i == selected) {
            std::cout << "> ";
        } else {
            std::cout << "  ";
        }
        std::cout << options[i] << "\n";
    }
}

int getMenuSelection() {
    int selected = 0;
    const int itemCount = 5;

    while (true) {
        clearScreen();
        showMenu(selected);

        int ch = getChar();
        if (ch == 0 || ch == 224) {
            int arrow = getChar();
            if (arrow == 72) { // up
                selected = (selected + itemCount - 1) % itemCount;
            } else if (arrow == 80) { // down
                selected = (selected + 1) % itemCount;
            }
        } else if (ch == 27) {
#ifndef _WIN32
            int next = getChar();
            if (next == '[') {
                int arrow = getChar();
                if (arrow == 'A') {
                    selected = (selected + itemCount - 1) % itemCount;
                } else if (arrow == 'B') {
                    selected = (selected + 1) % itemCount;
                }
            }
#endif
        } else if (ch == 13 || ch == '\n') {
            return selected + 1;
        } else if (ch >= '1' && ch <= '5') {
            return ch - '0';
        }
    }
}

void waitForEnter() {
    std::cout << "\nDevam etmek icin Enter'a basin...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
}

void addBook(std::vector<Book>& books, int& nextId) {
    Book newBook;
    newBook.id = nextId++;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Kitap adi: ";
    std::getline(std::cin, newBook.title);
    std::cout << "Yazari: ";
    std::getline(std::cin, newBook.author);
    newBook.isBorrowed = false;
    books.push_back(newBook);
    std::cout << "Kitap eklendi. ID: " << newBook.id << "\n";
}

void listBooks(const std::vector<Book>& books) {
    if (books.empty()) {
        std::cout << "Henuz kitap yok.\n";
        return;
    }

    std::cout << "\nKutuphanedeki Kitaplar:\n";
    for (const auto& book : books) {
        std::cout << "ID: " << book.id
                  << " | " << book.title
                  << " | " << book.author
                  << " | " << (book.isBorrowed ? "Oduncte" : "Musait")
                  << "\n";
    }
}

Book* findBookById(std::vector<Book>& books, int id) {
    for (auto& book : books) {
        if (book.id == id) {
            return &book;
        }
    }
    return nullptr;
}

void borrowBook(std::vector<Book>& books) {
    if (books.empty()) {
        std::cout << "Henuz kitap yok.\n";
        return;
    }
    int id;
    std::cout << "Odunc almak istedigin kitap ID'sini gir: ";
    std::cin >> id;
    Book* book = findBookById(books, id);
    if (book == nullptr) {
        std::cout << "Bu ID'li kitap bulunamadi.\n";
    } else if (book->isBorrowed) {
        std::cout << "Bu kitap zaten oduncte.\n";
    } else {
        book->isBorrowed = true;
        std::cout << "Kitap odunc alindi: " << book->title << "\n";
    }
}

void returnBook(std::vector<Book>& books) {
    if (books.empty()) {
        std::cout << "Henuz kitap yok.\n";
        return;
    }
    int id;
    std::cout << "Iade etmek istedigin kitap ID'sini gir: ";
    std::cin >> id;
    Book* book = findBookById(books, id);
    if (book == nullptr) {
        std::cout << "Bu ID'li kitap bulunamadi.\n";
    } else if (!book->isBorrowed) {
        std::cout << "Bu kitap zaten musait.\n";
    } else {
        book->isBorrowed = false;
        std::cout << "Kitap iade edildi: " << book->title << "\n";
    }
}

int main() {
    std::vector<Book> books;
    int nextId = 1;
    int choice = 0;

    while (true) {
        clearScreen();
        choice = getMenuSelection();

        switch (choice) {
            case 1:
                addBook(books, nextId);
                break;
            case 2:
                listBooks(books);
                break;
            case 3:
                borrowBook(books);
                break;
            case 4:
                returnBook(books);
                break;
            case 5:
                std::cout << "Cikis yapiliyor.\n";
                return 0;
            default:
                std::cout << "Gecersiz secim. Lutfen tekrar deneyin.\n";
                break;
        }

        waitForEnter();
    }

    return 0;
}
