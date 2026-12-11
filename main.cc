#include <drogon/drogon.h>

int main() {
    
    drogon::app().enableServerHeader(false);
    drogon::app().loadConfigFile("../config.json");
    drogon::app().enableSession(1200);
    
    drogon::app().run();
    return 0;
}