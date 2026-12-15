#include <iostream>
#include "utils.hpp"
#include "Logger_Static.hpp"
#include "testFile1.hpp"

using namespace std;

int main() {
    if (system("CLS")) {system("clear");}
    ConsoleHandler* cHandler = new ConsoleHandler();
    FileHandler* fHandler = new FileHandler("appLog.txt");
    initLogger(logLevel::Debug, 3, {cHandler, fHandler});

    logger().info("Start");
    logger().warning("Low Memmory");
    logger().error("Not Connected");
    logger().info("Restart");

    logger().getLogStats();

    logger().groupLogByLevel();

    logger().getByLevel(logLevel::Warning);

    cout << "=== iteration & clear ===\n";

    for (auto rec : logger()) {
        cout << rec.message << "\n";
    }

    logger().clearLog();

    for (auto rec : logger()) {
        cout << rec.message << "\n";
    }

    //testFunc(123);

    cout << "Press any key to exit..."; getch();
    return 0;
}