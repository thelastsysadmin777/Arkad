-- Create the database if it does not already exist.
-- Создать базу данных, если она ещё не существует.

CREATE DATABASE IF NOT EXISTS expense_tracker
CHARACTER SET utf8mb4;


-- Select the database that we will use.
-- Выбрать базу данных, которую мы будем использовать.

USE expense_tracker;


-- Create a table to store expenses.
-- Создать таблицу для хранения расходов.

CREATE TABLE IF NOT EXISTS expenses (

    -- Unique identification number for each expense.
    -- Уникальный идентификационный номер каждого расхода.

    id INT UNSIGNED AUTO_INCREMENT PRIMARY KEY,


    -- Date when the expense occurred.
    -- Дата, когда был произведён расход.

    spent_on DATE NOT NULL,


    -- Expense category, such as food or transportation.
    -- Категория расхода, например питание или транспорт.

    category VARCHAR(40) NOT NULL,


    -- Store the expense amount with two decimal places.
    -- Хранить сумму расхода с двумя знаками после запятой.

    -- The amount must be greater than zero.
    -- Сумма должна быть больше нуля.

    amount DECIMAL(12,2) NOT NULL CHECK (amount > 0),


    -- Optional description of the expense.
    -- Необязательное описание расхода.

    -- The default value is an empty string.
    -- Значение по умолчанию — пустая строка.

    note VARCHAR(160) NOT NULL DEFAULT '',


    -- Create an index to improve search performance by date.
    -- Создать индекс для ускорения поиска по дате.

    INDEX by_date (spent_on, id)

)

-- Use the InnoDB storage engine.
-- Использовать механизм хранения данных InnoDB.

ENGINE=InnoDB;
