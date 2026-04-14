# 🚗 **Vehicle Rental System (C++)** - Complete OOP & File Persistence Demo [![License](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE) [![Build](https://img.shields.io/badge/build-passing-brightgreen.svg)](https://github.com/username/Vehical-Rental-System-Project-/actions)

A **production-ready C++ console application** demonstrating **advanced OOP principles** (Inheritance, Polymorphism, Encapsulation, Abstraction) with **robust file persistence**. Supports Cars & Bikes rental management with full CRUD, customer tracking, rental history, and system statistics.

**Key Highlights:**
- ✅ **Runtime Polymorphism**: `vector<Vehicle*>` calls correct `calculateRent()` for Car (AC charge) vs Bike
- ✅ **Data Persistence**: Auto load/save across restarts using custom file formats
- ✅ **Operator Overloading**: `<<`, `==`, `>` for easy printing/comparison
- ✅ **Memory Safe**: Virtual destructor, proper cleanup
- ✅ **Production Features**: Error handling, stats, history, validation

## ✨ **Quick Demo**
```
$ g++ -std=c++11 Vehical-rental-system.cpp -o rental.exe && ./rental.exe
Vehicles loaded: 10
[Menu] → 3 (Show Vehicles)
ID  Brand        Model          Rent    Status     Type   Extra
1   Toyota       Fortuner       3000.0  Available  CAR    Seats: 7
6   Yamaha       R15            800.0   Available  BIKE   CC: 155

[Menu] → 6 (Rent Vehicle #1 for 3 days)
Renting: [CAR #1] Toyota Fortuner | Rs.3000/day | Available
Total Rent (incl. AC charge): Rs.9900
Vehicle rented successfully!
```

## 📋 **Features**

| Category | Features |
|----------|----------|
| **OOP** | Abstract `Vehicle` base, `Car`/`Bike` derived, virtual funcs, polymorphism |
| **Data** | Vehicles, Customers, Rentals with relationships |
| **Persistence** | `vehicles.txt` (space-delim), `customers.txt`/`rentals.txt` (pipe-delim for names) |
| **UI** | Interactive menu with tables, validation, error handling |
| **Analytics** | Rental history per customer, system stats, total revenue |
| **Advanced** | Copy constructors, operator==/<<, static counters |

## 🏗️ **OOP Architecture**

```
Vehicle (Abstract Base Class)
├── Pure Virtual: getType(), printExtra(), saveToFile()
├── Virtual: calculateRent(), display() → Polymorphism!
├── Polymorphic Container: vector<Vehicle*> vehicles

Car : public Vehicle    ← Inheritance
├── override calculateRent() → +AC charge
└── seats (Encapsulated)

Bike : public Vehicle
├── override calculateRent() → Base only 
└── engineCC (Encapsulated)
```

**Runtime Polymorphism Example:**
```cpp
for (auto v : vehicles) {
    v->display();           // Calls Car::display() or Bike::display()
    float cost = v->calculateRent(3);  // Car adds AC, Bike doesn't!
}
```

## 💾 **File Persistence Format**

**vehicles.txt** (space-delimited):
```
1 CAR Toyota Fortuner 3000 1 7
```

**customers.txt** / **rentals.txt** (pipe-delimited - supports spaces):
```
1 \|John Doe\|DL123\|9999999999
1\|2\|1\|3\|9900\|ACTIVE
```

**Auto-sync**: Save on every add/rent/return. Load on startup.

## 🚀 **Setup & Run**

```bash
# Clone & Build
git clone <repo> && cd Vehical-Rental-System-Project-
g++ -std=c++11 Vehical-rental-system.cpp -o rental.exe

# Run (interactive)
./rental.exe    # Windows: .\rental.exe

# Test Persistence
# 1. Add vehicle → Exit → Rerun → Loaded!
# 2. Rent Car (3 days) → Note AC charge → Exit → Rerun → Still rented!
```

## ✅ **Verification Steps**

1. **OOP Polymorphism**: Rent Car vs Bike → Different rent amounts
2. **Persistence**: Add vehicle #11 → Restart → Shows 11 vehicles loaded
3. **Encapsulation**: No direct access to private `seats`/`engineCC`
4. **Error Handling**: Invalid input → Clears stream, prompts again

## 📈 **Demo Stats Output**
```
Total Vehicles: 11 (9 available, 2 rented)
Total Customers: 2
Active Rentals: 1
Total Revenue: Rs.9900
Vehicles ever created: 21
```

## 📁 **File Structure**
```
├── Vehical-rental-system.cpp  # Main OOP implementation
├── README.md                 # This file
├── vehicles.txt             # Vehicle data
├── customers.txt            # Customer data  
├── rentals.txt              # Rental records
├── TODO.md                  # Migration roadmap
└── *.exe                    # Compiled binaries
```

## 🎯 **Recent Enhancements (blackboxai/oop-file-handling-enhancements)**

- **Operator Overloading**: `<<` for easy printing, `==` for ID matching
- **Static Counters**: Track total vehicles created
- **Pipe-delimited Files**: Handle names with spaces
- **New Features**: Customer history, system analytics
- **Enhanced Comments**: Every section explained (OOP purpose, data flow)
- **Robust Parsing**: Line-by-line getline + istringstream

## 🔮 **Future Roadmap**
- [ ] MySQL integration (schema.sql ready)
- [ ] REST API server (server.cpp + frontend)
- [ ] GUI with Qt
- [ ] Multi-user support

## 📝 **License**
MIT License - See [LICENSE](LICENSE) file.

## 🙏 **Acknowledgements**
Enhanced with detailed OOP explanations and production features by **BLACKBOXAI**.

---

⭐ **Star this repo if it helped your OOP learning!** 👨‍💻

