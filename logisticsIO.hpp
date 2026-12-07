
#ifndef LOGISTICS_IO_HPP
#define LOGISTICS_IO_HPP

#include "database/dbConnection.hpp"
#include "auth/auth.hpp"

class EmployeeManager {
private:
    DBConnection& db;//object
    const LoggedInUser& currentUser;//struct
public:
    EmployeeManager(DBConnection& connection, const LoggedInUser& user);

    void showMenu();
    void viewEmployees();
    void addEmployee();
    void updateEmployee();
    void deleteEmployee();
};

class ShipManager {
    private:
        DBConnection& db;
        const LoggedInUser& currentUser;
    public:
        ShipManager(DBConnection& connection, const LoggedInUser& user);
        void showMenu();
        void viewShips();
        void addShip();
        void updateShip();
        void deleteShip();
    };
  
class RouteManager {
private:
    DBConnection& db;
    const LoggedInUser& currentUser;

public:
    RouteManager(DBConnection& connection, const LoggedInUser& user);
    void showMenu();
    void viewRoutes();
    void addRoute();
    void updateRoute();
    void deleteRoute();
    void viewPorts();
    void addRouteStops();
};

class ShipmentManager {
private:
    DBConnection& db;
    const LoggedInUser& currentUser;

public:
    ShipmentManager(DBConnection& connection, const LoggedInUser& user);

    void showMenu();
    void viewShipments();
    void addShipment();
    void updateShipment();
    void deleteShipment();
};
    
class LogisticsApp {
private:
    DBConnection& db;
    const LoggedInUser& currentUser;

public:
    LogisticsApp(DBConnection& connection, const LoggedInUser& user);
    void run();
};
#endif
