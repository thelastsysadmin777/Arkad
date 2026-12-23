-- Create the database if it does not already exist.
CREATE DATABASE IF NOT EXISTS expense_tracker
CHARACTER SET utf8mb4;


-- Select the database that we will use.
USE expense_tracker;

-- Create a table to store expenses.
CREATE TABLE IF NOT EXISTS expenses (

    -- Unique identification number for each expense.
    id INT UNSIGNED AUTO_INCREMENT PRIMARY KEY,


    -- Date when the expense occurred.
    spent_on DATE NOT NULL,

    -- Expense category, such as food or transportation.
    category VARCHAR(40) NOT NULL,


    -- Store the expense amount with two decimal places.
    -- The amount must be greater than zero.
    amount DECIMAL(12,2) NOT NULL CHECK (amount > 0),


    -- Optional description of the expense.
    -- Необязательное описание расхода.

    -- The default value is an empty string.
    note VARCHAR(160) NOT NULL DEFAULT '',


    -- Create an index to improve search performance by date.

    INDEX by_date (spent_on, id)

)

-- Use the InnoDB storage engine.
ENGINE=InnoDB;
