CREATE DATABASE IF NOT EXISTS library_db;

USE library_db;

CREATE TABLE IF NOT EXISTS categories (
    category_id INT AUTO_INCREMENT PRIMARY KEY,
    category_name VARCHAR(100) NOT NULL
);

CREATE TABLE IF NOT EXISTS books (
    book_id INT AUTO_INCREMENT PRIMARY KEY,
    title VARCHAR(150) NOT NULL,
    author VARCHAR(100) NOT NULL,
    category_id INT,
    publish_year INT,
    quantity INT NOT NULL,
    FOREIGN KEY (category_id)
    REFERENCES categories(category_id)
);

CREATE TABLE IF NOT EXISTS readers (
    reader_id INT AUTO_INCREMENT PRIMARY KEY,
    first_name VARCHAR(50) NOT NULL,
    last_name VARCHAR(50) NOT NULL,
    phone VARCHAR(20)
);

CREATE TABLE IF NOT EXISTS borrowings (
    borrowing_id INT AUTO_INCREMENT PRIMARY KEY,
    book_id INT NOT NULL,
    reader_id INT NOT NULL,
    borrow_date DATE NOT NULL,
    return_date DATE,
    status VARCHAR(30) DEFAULT 'Borrowed',
    FOREIGN KEY (book_id) REFERENCES books(book_id),
    FOREIGN KEY (reader_id) REFERENCES readers(reader_id)
);

INSERT INTO categories (category_name)
VALUES
('Novel'),
('Science'),
('History'),
('Programming');

INSERT INTO books (title, author, category_id, publish_year, quantity)
VALUES
('The Little Prince', 'Antoine de Saint-Exupery', 1, 1943, 5),
('Clean Code', 'Robert Martin', 4, 2008, 3),
('Brief History of Time', 'Stephen Hawking', 2, 1988, 4),
('The Alchemist', 'Paulo Coelho', 1, 1988, 6);

INSERT INTO readers (first_name, last_name, phone)
VALUES
('Ani', 'Petrosyan', '091111111'),
('Aram', 'Hakobyan', '093222222'),
('Davit', 'Sargsyan', '077333333');
