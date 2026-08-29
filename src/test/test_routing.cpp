#include "Routing.hpp"
#include <iostream>
#include <cassert>
#include <sys/stat.h>
#include <unistd.h>

void test_no_location()
{
	std::cout << "\n=== TEST: no matching location ===\n";

	Config config;

	ServerConfig server;
	server.server_name = "localhost";
	server.port = 8080;
	server.root = "./test_www";
	server.index = "index.html";

	config.servers.push_back(server);

	Request request;
	request.path = "/hello.html";
	request.headers["host"] = "localhost";
	request.method = GET;

	Route route = processRoute(config, request);

	std::cout << "filesystemPath: " << route.filesystemPath << "\n";
	std::cout << "errorCode: " << route.errorCode << "\n";

	assert(route.config != nullptr);
	assert(route.location_config == nullptr);
	assert(route.filesystemPath == "./test_www/hello.html");

	std::cout << "PASSED\n";
}

void test_matching_location()
{
	std::cout << "\n=== TEST: matching location ===\n";

	Config config;

	ServerConfig server;
	server.server_name = "localhost";
	server.port = 8080;
	server.root = "./test_www";
	server.index = "index.html";

	LocationConfig location;
	location.path = "/images";
	location.root = "./test_images";

	server.locations.push_back(location);
	config.servers.push_back(server);

	Request request;
	request.path = "/images/cat.jpg";
	request.headers["host"] = "localhost";
	request.method = GET;

	Route route = processRoute(config, request);

	std::cout << "filesystemPath: " << route.filesystemPath << "\n";
	std::cout << "errorCode: " << route.errorCode << "\n";

	assert(route.config != nullptr);
	assert(route.location_config != nullptr);
	assert(route.filesystemPath == "./test_images/cat.jpg");

	std::cout << "PASSED\n";
}

void test_no_server()
{
	std::cout << "\n=== TEST: no matching server ===\n";

	Config config;

	ServerConfig server;
	server.server_name = "localhost";
	server.port = 8080;
	server.root = "./test_www";

	config.servers.push_back(server);

	Request request;
	request.path = "/hello.html";
	request.headers["host"] = "does-not-exist";
	request.method = GET;

	Route route = processRoute(config, request);

	std::cout << "errorCode: " << route.errorCode << "\n";

	assert(route.config == nullptr);
	assert(route.errorCode == 404);

	std::cout << "PASSED\n";
}

int main()
{
	test_no_location();
	test_matching_location();
	test_no_server();

	std::cout << "\n=== ALL TESTS PASSED ===\n";

	return 0;
}