#include "Request.hpp"
#include "Response.hpp"
#include "Routing.hpp"
#include "Cgi.hpp"


//query string?

int main() {
	Request request; 
	request.method = GET;
	request.path = "src/test/test_cgi/get-this.py";
	request.query_string = "a=4";
	request.version = "HTTP/1.1";

	request.headers["content-length"] = "0";
	request.body = "";

	Route route;
	route.config = nullptr;
	route.location_config = nullptr;
	route.filesystemPath = "src/test/test_cgi/get-this.py";

	Response response;

	std::cout << "testing cgi!\n" << std::endl;
	//GET request (empty body)
	process_cgi(route, request, response);
	std::cout << "test a GET request:" << std::endl;
	// response.print();
	std::cout << "content type: " << response.headers["Content-Type"]
		<< "\nbody: " << response.body << std::endl;

	
	
	//request without body length
	request.headers.clear();
	request.version = "HTTP/1.1";
	process_cgi(route, request, response);
	std::cout << "\nsame request without content-length given:\n"
		<<"content type: " << response.headers["content-type"]
		<< "\nbody: " << response.body << std::endl;
	

	//POST request (small body)
	request.method = POST;
	request.path = "src/test/test_cgi/read-write.py";
	route.filesystemPath = "src/test/test_cgi/read-write.py";
	request.headers["content-length"] = "15";
	request.body = "that's a buffer";

	process_cgi(route, request, response);
	std::cout << "\ntest a post response with a small body: " << std::endl;
	// response.print();
	std::cout  << "we're trying to body a buffer passed from the parent\n" 
		<< "body:\n" << request.body << std::endl;



	//POST request (extra long body)
	request.body = std::string(100000, 'A');
	request.headers["content-length"] = "100000";
	process_cgi(route, request, response);
	std::cout << "\nnow we're processing a request with a very long body - 100 000 'A's:\n";
	std::cout << "size of the output: " << response.body.size() << std::endl;

	//big CGI-generated output (an dthe input body stays extra long, 
	//so without pollng it fails already)
	request.path = "src/test/test_cgi/screaming.py";
	route.filesystemPath = "src/test/test_cgi/screaming.py";
	process_cgi(route, request, response);
	std::cout << "\nnow the child produces a big body itself: 100 000 'E's:\n"
		<< "size of the output: " << response.body.size() << std::endl;

	//environmental parameters
	request.path = "src/test/test_cgi/print-envp.py";
	route.filesystemPath = "src/test/test_cgi/print-envp.py";
	process_cgi(route, request, response);
	std::cout << "\nnow we're printing the environment table out of the child process:\n" 
		<< response.body << std::endl;

	//failure
	request.path = "src/test/test_cgi/literally-no-child.py";
	route.filesystemPath = "src/test/test_cgi/literally-no-child.py";
	std::cout << "\nnow we will try to access a non-existent child:\n" << std::endl;
	process_cgi(route, request, response);

	//relative access
	request.path = "src/test/test_cgi/folder-checker.py";
	route.filesystemPath = "src/test/test_cgi/folder-checker.py";
	request.body = "bup";
	process_cgi(route, request, response);
	std::cout << "\nnow we're checking for whether the file can "
		<< "access the files in the same folder without an absolute path:\n"
		<<	response.body << std::endl;
	
	//additional interpreter
	request.path = "src/test/test_cgi/php-huh.php";
	route.filesystemPath = "src/test/test_cgi/php-huh.php";
	process_cgi(route, request, response);
	std::cout << "\nand this is whether the additional interpreter works:\n"
			<< response.body << std::endl;

	//header parsing
	request.path = "src/test/test_cgi/headers-no-length.py";
	route.filesystemPath = "src/test/test_cgi/headers-no-length.py";
	process_cgi(route, request, response);
	std::cout << "\nparsing a file that doesn't send the length of the content"
		<< "but sends a specific status:\n" << std::endl;
	response.print();


}


