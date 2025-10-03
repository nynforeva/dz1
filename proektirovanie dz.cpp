#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <algorithm>

class Book {
private:
    std::string title;
    std::string author;
    std::string isbn;
    int copies;

public:
    Book(const std::string& t, const std::string& a, const std::string& i, int c)
        : title(t), author(a), isbn(i), copies(c) {
    }

    std::string getTitle() const { return title; }
    std::string getAuthor() const { return author; }
    std::string getISBN() const { return isbn; }
    int getCopies() const { return copies; }

    void addCopies(int n) { copies += n; }
    bool borrowCopy() {
        if (copies > 0) {
            copies--;
            return true;
        }
        return false;
    }
    void returnCopy() { copies++; }
};

class Reader {
private:
    std::string name;
    int id;

public:
    Reader(const std::string& n, int i) : name(n), id(i) {}

    std::string getName() const { return name; }
    int getId() const { return id; }
};
class ILibraryService {
public:
    virtual void addBook(const Book& book) = 0;
    virtual void removeBook(const std::string& isbn) = 0;
    virtual void registerReader(const Reader& reader) = 0;
    virtual void removeReader(int readerId) = 0;
    virtual bool lendBook(const std::string& isbn, int readerId) = 0;
    virtual void returnBook(const std::string& isbn, int readerId) = 0;
    virtual void showBooks() const = 0;
    virtual ~ILibraryService() = default;
};

class Library : public ILibraryService {
private:
    std::vector<Book> books;
    std::vector<Reader> readers;

public:
    void addBook(const Book& book) override {
        books.push_back(book);
    }

    void removeBook(const std::string& isbn) override {
        books.erase(std::remove_if(books.begin(), books.end(),
            [&](const Book& b) { return b.getISBN() == isbn; }),
            books.end());
    }

    void registerReader(const Reader& reader) override {
        readers.push_back(reader);
    }

    void removeReader(int readerId) override {
        readers.erase(std::remove_if(readers.begin(), readers.end(),
            [&](const Reader& r) { return r.getId() == readerId; }),
            readers.end());
    }

    bool lendBook(const std::string& isbn, int readerId) override {
        auto it = std::find_if(books.begin(), books.end(),
            [&](Book& b) { return b.getISBN() == isbn; });

        if (it != books.end() && it->borrowCopy()) {
            std::cout << "Книга \"" << it->getTitle() << "\" выдана читателю ID " << readerId << "\n";
            return true;
        }
        std::cout << "Книга недоступна для выдачи.\n";
        return false;
    }

    void returnBook(const std::string& isbn, int readerId) override {
        auto it = std::find_if(books.begin(), books.end(),
            [&](Book& b) { return b.getISBN() == isbn; });

        if (it != books.end()) {
            it->returnCopy();
            std::cout << "Читатель ID " << readerId << " вернул книгу \"" << it->getTitle() << "\"\n";
        }
    }

    void showBooks() const override {
        std::cout << "Список книг в библиотеке:\n";
        for (const auto& b : books) {
            std::cout << "- " << b.getTitle() << " (" << b.getAuthor()
                << "), ISBN: " << b.getISBN()
                << ", доступно: " << b.getCopies() << "\n";
        }
    }
};

//    тестирование
int main() {
    std::unique_ptr<ILibraryService> library = std::make_unique<Library>();

    library->addBook(Book("Война и мир", "Л. Толстой", "1111", 3));
    library->addBook(Book("Преступление и наказание", "Ф. Достоевский", "2222", 2));
    library->addBook(Book("Мастер и Маргарита", "М. Булгаков", "3333", 1));

    library->registerReader(Reader("Иван", 1));
    library->registerReader(Reader("Мария", 2));

    library->showBooks();

   
    library->lendBook("1111", 1);
    library->lendBook("3333", 2);

    library->returnBook("1111", 1);

    library->showBooks();

    return 0;
}
