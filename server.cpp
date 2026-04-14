#include "httplib.h"

#include <iostream>
#include <mysql.h>
#include <string>
#include <iomanip>
#include <sstream>
#include <vector>
#include <map>
#include <cstdlib>
#include <cstring>

using namespace std;
using namespace httplib;

// Vehicle struct
struct Vehicle {
    int id;
    string type;
    string brand;
    string model;
    double rent_per_day;
    bool is_available;
    int extra_info;
};

// RentalDB class (reused)
class RentalDB {
private:
    MYSQL* conn;

    string escapeString(const string& s) {
        string escaped;
        size_t pos = 0;
        size_t start = 0;
        while ((pos = s.find("'", start)) != string::npos) {
            escaped += s.substr(start, pos - start) + "\\'";
            start = pos + 1;
        }
        escaped += s.substr(start);
        return escaped;
    }

public:
    RentalDB() : conn(nullptr) {}

    ~RentalDB() {
        if (conn) mysql_close(conn);
    }

    bool connect() {
        conn = mysql_init(NULL);
        if (mysql_real_connect(conn, "localhost", "root", "password", "rental_db", 3306, NULL, 0)) {
            mysql_query(conn, "SET NAMES utf8");
            return true;
        }
        return false;
    }

    vector<Vehicle> listVehicles() {
        vector<Vehicle> vehicles;
        if (mysql_query(conn, "SELECT id, type, brand, model, rent_per_day, is_available, extra_info FROM vehicles ORDER BY id")) return vehicles;

        MYSQL_RES* res = mysql_store_result(conn);
        MYSQL_ROW row;
        while ((row = mysql_fetch_row(res))) {
            Vehicle v;
            v.id = atoi(row[0]);
            v.type = row[1];
            v.brand = row[2];
            v.model = row[3];
            v.rent_per_day = atof(row[4]);
            v.is_available = atoi(row[5]);
            v.extra_info = atoi(row[6]);
            vehicles.push_back(v);
        }
        mysql_free_result(res);
        return vehicles;
    }

    bool addVehicle(const string& brand, const string& model, const string& typ, double rent, int extra) {
        stringstream ss;
        ss << "INSERT INTO vehicles (type, brand, model, rent_per_day, extra_info, is_available) VALUES ('" << escapeString(typ) << "', '" << escapeString(brand) << "', '" << escapeString(model) << "', " << rent << ", " << extra << ", TRUE)";
        return mysql_query(conn, ss.str().c_str()) == 0;
    }

    string vehiclesToJson(const vector<Vehicle>& vehicles) {
        stringstream ss;
        ss << "[";
        for (size_t i = 0; i < vehicles.size(); ++i) {
            if (i > 0) ss << ",";
            const auto& v = vehicles[i];
            ss << "{\"id\":" << v.id << 
                ",\"type\":\"" << v.type << "\"" << 
                ",\"brand\":\"" << v.brand << "\"" <<
                ",\"model\":\"" << v.model << "\"" <<
                ",\"rent_per_day\":" << v.rent_per_day <<
                ",\"is_available\":" << (v.is_available ? "true" : "false") <<
                ",\"extra_info\":" << v.extra_info << 
                "}";
        }
        ss << "]";
        return ss.str();
    }
};

int main() {
    RentalDB db;
    if (!db.connect()) {
        cerr << "DB connection failed" << endl;
        return 1;
    }

    Server svr;

    // GET /vehicles - list from DB
    svr.Get("/vehicles", [&db](const Request&, Response& res) {
        auto vehicles = db.listVehicles();
        string json = db.vehiclesToJson(vehicles);
        res.set_header("Access-Control-Allow-Origin", "*");
        res.set_content(json, "application/json");
    });

    // POST /vehicles - add new
    svr.Post("/vehicles", [&db](const Request& req, Response& res) {
        // Simple JSON parse for demo (find "brand":"value")
        string body = req.body;
        string brand = body.substr(body.find("\"brand\":") + 9);
        brand = brand.substr(0, brand.find("\","));
        string model = body.substr(body.find("\"model\":") + 10);
        model = model.substr(0, model.find("\","));
        string typ = body.substr(body.find("\"type\":") + 9);
        typ = typ.substr(0, typ.find("\","));
        size_t rent_pos = body.find("\"rent_per_day\":");
        double rent = atof(body.substr(rent_pos + 16, body.find(",", rent_pos) - rent_pos - 16).c_str());
        size_t extra_pos = body.find("\"extra_info\":");
        int extra = atoi(body.substr(extra_pos + 14).c_str());

        if (db.addVehicle(brand, model, typ, rent, extra)) {
            res.set_content("{\"status\":\"added\"}", "application/json");
        } else {
            res.status = 500;
            res.set_content("{\"error\":\"add failed\"}");
        }
    });

    // CORS
    svr.set_pre_routing_handler([&](const Request&, Response& res) {
        res.set_header("Access-Control-Allow-Origin", "*");
        res.set_header("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
        res.set_header("Access-Control-Allow-Headers", "Content-Type");
    });

    cout << "API Server running on http://localhost:8080/vehicles" << endl;
    svr.listen("0.0.0.0", 8080);

    return 0;
}

