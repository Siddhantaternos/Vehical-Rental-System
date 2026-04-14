-- MySQL Schema for Vehicle Rental System
-- Run in Workbench: localhost, root/password, create 'rental_db'

CREATE DATABASE IF NOT EXISTS rental_db;
USE rental_db;

-- Vehicles table (migrated from vehicles.txt)
CREATE TABLE vehicles (
    id INT PRIMARY KEY AUTO_INCREMENT,
    type ENUM('CAR', 'BIKE'),
    brand VARCHAR(50),
    model VARCHAR(50),
    rent_per_day DECIMAL(10,2),
    is_available BOOLEAN DEFAULT TRUE,
    extra_info INT
);

-- Customers table
CREATE TABLE customers (
    id INT PRIMARY KEY AUTO_INCREMENT,
    name VARCHAR(100),
    phone VARCHAR(15),
    email VARCHAR(100)
);

-- Rentals table
CREATE TABLE rentals (
    id INT PRIMARY KEY AUTO_INCREMENT,
    rental_id VARCHAR(20),
    customer_id INT,
    vehicle_id INT,
    rent_start_date DATE,
    rent_days INT,
    total_amount DECIMAL(10,2),
    FOREIGN KEY (customer_id) REFERENCES customers(id),
    FOREIGN KEY (vehicle_id) REFERENCES vehicles(id)
);

-- Migrate data from vehicles.txt
INSERT INTO vehicles (id, type, brand, model, rent_per_day, is_available, extra_info) VALUES
(1, 'CAR', 'Toyota', 'Fortuner', 3000, TRUE, 7),
(2, 'CAR', 'Honda', 'City', 2200, TRUE, 5),
(3, 'CAR', 'Hyundai', 'Creta', 2500, TRUE, 5),
(4, 'CAR', 'Mahindra', 'Thar', 3500, TRUE, 4),
(5, 'CAR', 'Tata', 'Nexon', 2000, TRUE, 5),
(6, 'BIKE', 'Yamaha', 'R15', 800, TRUE, 155),
(7, 'BIKE', 'KTM', 'Duke390', 1200, TRUE, 373),
(8, 'BIKE', 'RoyalEnfield', 'Classic350', 1000, TRUE, 349),
(9, 'BIKE', 'Bajaj', 'Pulsar220', 700, TRUE, 220),
(10, 'BIKE', 'TVS', 'ApacheRTR', 750, TRUE, 160);

SELECT 'Database setup complete. Tables created and data migrated.' AS status;

