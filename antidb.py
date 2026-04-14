import mysql.connector
from datetime import date

import getpass

# --- CONNECTIVITY: The Bridge between Python and MySQL ---
def get_db():
    db_password = getpass.getpass("Enter MySQL root password: ")
    return mysql.connector.connect(
        host="localhost",
        user="root",
        password="siddhant@123",
        database="rental_db"
    )

def run_project():
    conn = get_db()
    cursor = conn.cursor()

    print("=== VEHICLE RENTAL SYSTEM: CONNECTIVITY DEMO ===")
    
    # 1. READ OPERATION (The 'Frontend' fetching data)
    print("\n[SELECT] Fetching available vehicles...")
    cursor.execute("SELECT id, brand, model, rent_per_day FROM vehicles WHERE is_available = TRUE")
    for (v_id, brand, model, price) in cursor.fetchall():
        print(f"ID: {v_id} | {brand} {model} | Rs. {price}/day")

    # 2. TRANSACTION (TCL: Commit/Rollback)
    print("\n--- New Rental Transaction ---")
    c_name = input("Enter Customer Name: ")
    v_id = int(input("Enter Vehicle ID to Rent: "))
    days = int(input("Number of Days: "))

    try:
        # Step A: INSERT Customer (DDL/DML)
        cursor.execute("INSERT INTO customers (name) VALUES (%s)", (c_name,))
        cust_id = cursor.lastrowid # Getting the Primary Key

        # Step B: Calculate Total (Logic)
        cursor.execute("SELECT rent_per_day FROM vehicles WHERE id = %s", (v_id,))
        price = cursor.fetchone()[0]
        total = price * days

        # Step C: INSERT Rental (FOREIGN KEY connection)
        cursor.execute("""
            INSERT INTO rentals (vehicle_id, customer_id, rent_start_date, rent_days, total_amount) 
            VALUES (%s, %s, %s, %s, %s)
        """, (v_id, cust_id, date.today(), days, total))

        # Step D: UPDATE Availability (Data Consistency)
        cursor.execute("UPDATE vehicles SET is_available = FALSE WHERE id = %s", (v_id,))

        conn.commit() # TCL: Saving changes permanently
        print(f"\n[SUCCESS] Transaction Committed. Total: Rs.{total}")

    except Exception as e:
        conn.rollback() # TCL: Undo if anything fails
        print(f"\n[ERROR] Transaction Rolled Back: {e}")

    # 3. THE JOIN REPORT (Relational Algebra)
    print("\n[JOIN] Generating Rental Report (Linking 3 Tables)...")
    cursor.execute("SELECT * FROM rental_report") # Using the VIEW you made in SQL
    print(f"{'ID':<5} {'Customer':<15} {'Vehicle':<15} {'Total':<10}")
    for row in cursor.fetchall():
        print(f"{row[0]:<5} {row[1]:<15} {row[2]} {row[3]:<10} Rs.{row[5]}")

    conn.close()

if __name__ == "__main__":
    run_project()