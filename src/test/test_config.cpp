#include "ServerConfig.hpp"

//need to switch to a difficult config at the beginning of the parseConfig function
int main() {
    try {
        Config config = parseConfig();
		printConfig(config);
    }
    catch (const ConfigException& e) {
        std::cerr << e.what() << std::endl;
    }
}