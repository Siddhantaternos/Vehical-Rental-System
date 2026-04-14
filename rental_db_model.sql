-- Vehicle Rental DB Model - Open in MySQL Workbench
-- File: rental_db_model.sql

DROP DATABASE IF EXISTS rental_db;
CREATE DATABASE rental_db;
USE rental_db;

-- Vehicles Table (from vehicles.txt)
CREATE TABLE vehicles (
    id INT PRIMARY KEY AUTO_INCREMENT,
    type ENUM('CAR', 'BIKE') NOT NULL,
    brand VARCHAR(50) NOT NULL,
    model VARCHAR(50) NOT NULL,
    rent_per_day DECIMAL(10,2) NOT NULL,
    is_available BOOLEAN DEFAULT TRUE,
    extra_info INT,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

-- Customers Table
CREATE TABLE customers (
    id INT PRIMARY KEY AUTO_INCREMENT,
    name VARCHAR(100) NOT NULL,
    phone VARCHAR(20),
    email VARCHAR(100),
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

-- Rentals Table (Report)
CREATE TABLE rentals (
    id INT PRIMARY KEY AUTO_INCREMENT,
    vehicle_id INT NOT NULL,
    customer_id INT NOT NULL,
    rent_start_date DATE NOT NULL,
    rent_days INT NOT NULL,
    total_amount DECIMAL(10,2) NOT NULL,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (vehicle_id) REFERENCES vehicles(id) ON DELETE CASCADE,
    FOREIGN KEY (customer_id) REFERENCES customers(id) ON DELETE CASCADE
);

-- Insert data from vehicles.txt
INSERT INTO vehicles (id, type, brand, model, rent_per_day, is_available, extra_info) VALUES
(1, 'CAR', 'Toyota', 'Fortuner', 3000.00, true, 7),
(2, 'CAR', 'Honda', 'City', 2200.00, true, 5),
(3, 'CAR', 'Hyundai', 'Creta', 2500.00, true, 5),
(4, 'CAR', 'Mahindra', 'Thar', 3500.00, true, 4),
(5, 'CAR', 'Tata', 'Nexon', 2000.00, true, 5),
(6, 'BIKE', 'Yamaha', 'R15', 800.00, true, 155),
(7, 'BIKE', 'KTM', 'Duke390', 1200.00, true, 373),
(8, 'BIKE', 'RoyalEnfield', 'Classic350', 1000.00, true, 349),
(9, 'BIKE', 'Bajaj', 'Pulsar220', 700.00, true, 220),
(10, 'BIKE', 'TVS', 'ApacheRTR', 750.00, true, 160);

-- Indexes for performance
CREATE INDEX idx_vehicle_available ON vehicles(is_available);
CREATE INDEX idx_vehicle_type ON vehicles(type);

-- View for Rental Report (JOIN like C++ code)
CREATE VIEW rental_report AS
SELECT r.id, c.name AS customer, v.brand, v.model, r.rent_days, r.total_amount, r.rent_start_date
FROM rentals r
JOIN customers c ON r.customer_id = c.id
JOIN vehicles v ON r.vehicle_id = v.id;

-- Sample Queries (run to test)
-- SELECT * FROM vehicles WHERE is_available = true;
-- SELECT * FROM rental_report;
-- SELECT type, COUNT(*) FROM vehicles GROUP BY type;

SELECT 'DB Model Created Successfully! Tables + Data ready.' AS status;

-- Ready for C++ connection: localhost/root/password/rental_db

