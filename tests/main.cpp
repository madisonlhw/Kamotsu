#include <iostream>

#include <Kamotsu/version.h>

int main(int argc, char* argv[]) {
	std::cout << "libkamotsu " << kamotsu::getVersion() << std::endl;
	return 0;
}